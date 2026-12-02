#include <errno.h>
#include <fcntl.h>      /* open, O_RDONLY... */
#include <stdint.h>     /* SIZE_MAX */
#include <unistd.h>     /* read, write, close, lseek, _exit */
#include "mini_lib.h"

static MYFILE *myfile_list = NULL;   /* Ex. 23 : liste des fichiers ouverts */

/* FOURNIE dans le squelette (version équivalente) : rappelle write
   jusqu'à ce que les n octets soient écrits. 0 = OK, -1 = erreur. */
int mini_write_all(int fd, const void *buf, size_t n)
{
    const char *p = buf;
    while (n > 0) {
        ssize_t w = write(fd, p, n);
        if (w == -1) {
            if (errno == EINTR) continue;
            return -1;
        }
        p += w;
        n -= (size_t)w;
    }
    return 0;
}

/* Ex. 12, 16, 28 : vider stdout, puis TOUS les fichiers, puis _exit */
void mini_exit(int code)
{
    mini_flush_stdout();                                  /* Ex. 16 */
    for (MYFILE *f = myfile_list; f != NULL; f = f->next) /* Ex. 28 */
        mini_fflush(f);
    _exit(code);                                          /* l'appel système */
}

/* Ex. 24 */
MYFILE *mini_fopen(const char *file, char mode)
{
    int options;
    switch (mode) {
    case 'r': options = O_RDONLY;                      break;
    case 'w': options = O_WRONLY | O_CREAT | O_TRUNC;  break;
    case 'a': options = O_WRONLY | O_CREAT | O_APPEND; break;
    case 'b': options = O_RDWR;                        break;
    default:
        errno = EINVAL;                       /* mode inconnu */
        return NULL;
    }
    int fd = open(file, options, 0644);
    if (fd == -1)
        return NULL;                          /* errno déjà rempli par open */

    MYFILE *f = mini_calloc(1, sizeof(MYFILE));
    if (f == NULL) {
        close(fd);                            /* ne pas laisser le fichier ouvert */
        return NULL;
    }
    f->fd = fd;
    f->mode = mode;
    f->ind_read = -1;                         /* tampons pas encore réservés */
    f->ind_write = -1;
    f->next = myfile_list;                    /* ajout en TÊTE de liste */
    myfile_list = f;
    return f;
}

/* Ex. 25 : lecture avec tampon */
ssize_t mini_fread(void *buffer, size_t size_element, size_t number_element, MYFILE *file)
{
    if (size_element != 0 && number_element > SIZE_MAX / size_element)
        return -1;                            /* protection Ex. 11 */
    size_t demande = size_element * number_element;

    if (file->ind_read == -1) {               /* 1er appel : réserver */
        file->buffer_read = mini_calloc(1, IOBUFFER_SIZE);
        if (file->buffer_read == NULL)
            return -1;
        file->ind_read = 0;
        file->lus = 0;                        /* existe mais vide */
    }

    size_t fait = 0;
    while (fait < demande) {
        if (file->ind_read == file->lus) {    /* a) tampon épuisé : UN read */
            ssize_t r = read(file->fd, file->buffer_read, IOBUFFER_SIZE);
            if (r == -1)
                return -1;
            if (r == 0)
                break;                        /* fin du fichier */
            file->lus = r;
            file->ind_read = 0;
        }
        size_t reste = (size_t)(file->lus - file->ind_read);   /* b) */
        size_t n = (reste < demande - fait) ? reste : demande - fait;
        mini_memcpy((unsigned char *)buffer + fait,             /* c) */
                    file->buffer_read + file->ind_read, n);
        file->ind_read += (ssize_t)n;                           /* d) */
        fait += n;
    }
    return (ssize_t)fait;
}

/* Ex. 27 : forcer l'écriture du tampon */
int mini_fflush(MYFILE *file)
{
    if (file->buffer_write == NULL || file->ind_write <= 0)
        return 0;
    int r = mini_write_all(file->fd, file->buffer_write, (size_t)file->ind_write);
    file->ind_write = 0;
    return r == 0 ? 0 : -1;
}

/* Ex. 26 (+ Ex. 27.3 et Ex. 32) : écriture avec tampon */
ssize_t mini_fwrite(const void *buffer, size_t size_element, size_t number_element, MYFILE *file)
{
    if (size_element != 0 && number_element > SIZE_MAX / size_element)
        return -1;
    size_t n = size_element * number_element;

    /* Ex. 32 : des octets ont été lus d'avance mais pas donnés ?
       Le noyau est trop loin : reculer d'autant avant d'écrire. */
    if (file->ind_read != -1 && file->ind_read < file->lus) {
        if (lseek(file->fd, -(file->lus - file->ind_read), SEEK_CUR) == -1)
            return -1;
        file->ind_read = 0;                   /* vider le tampon de lecture */
        file->lus = 0;
    }

    if (file->ind_write == -1) {              /* 1er appel : réserver */
        file->buffer_write = mini_calloc(1, IOBUFFER_SIZE);
        if (file->buffer_write == NULL)
            return -1;
        file->ind_write = 0;
    }

    const char *src = buffer;
    for (size_t i = 0; i < n; i++) {
        file->buffer_write[file->ind_write] = src[i];
        file->ind_write++;
        if (file->ind_write == IOBUFFER_SIZE) {   /* plein : on vide */
            if (mini_fflush(file) == -1)
                return -1;
        }
    }
    return (ssize_t)n;
}

/* Ex. 29 : l'ORDRE compte */
int mini_fclose(MYFILE *file)
{
    int r1 = mini_fflush(file);               /* 1. vider tant que fd est ouvert */

    if (myfile_list == file) {                /* 2. retirer de la liste */
        myfile_list = file->next;
    } else {
        MYFILE *prec = myfile_list;
        while (prec != NULL && prec->next != file)
            prec = prec->next;
        if (prec != NULL)
            prec->next = file->next;          /* le précédent saute par-dessus */
    }

    int r2 = close(file->fd);                 /* 3. fermer */
    mini_free(file->buffer_read);             /* 4. libérer (mini_free(NULL) ne fait rien) */
    mini_free(file->buffer_write);
    mini_free(file);
    return (r1 == -1 || r2 == -1) ? -1 : 0;   /* 5. */
}

/* Ex. 30 */
int mini_fputc(MYFILE *file, char c)
{
    return mini_fwrite(&c, 1, 1, file) == 1 ? 0 : -1;
}

int mini_fgetc(MYFILE *file)
{
    unsigned char c;                          /* 0 à 255 */
    ssize_t r = mini_fread(&c, 1, 1, file);
    if (r == -1)
        return -2;                            /* erreur */
    if (r == 0)
        return MINI_EOF;                      /* -1 : fin du fichier */
    return c;
}

/* Ex. 31 : une ligne sans le '\n', terminée par '\0' */
ssize_t mini_getline(MYFILE *file, char *buf, size_t size)
{
    size_t ranges = 0;                        /* caractères rangés dans buf */
    size_t lus = 0;                           /* caractères lus en tout     */
    while (1) {
        int c = mini_fgetc(file);
        if (c == -2)
            return -1;                        /* erreur de lecture */
        if (c == '\n')
            break;                            /* fin de la ligne */
        if (c == MINI_EOF) {
            if (lus == 0)
                return -1;                    /* plus rien : fichier fini */
            break;                            /* dernière ligne sans '\n' */
        }
        lus++;
        if (size > 0 && ranges < size - 1)    /* garder une case pour '\0' */
            buf[ranges++] = (char)c;
        /* sinon : on continue à lire sans ranger (ligne coupée) */
    }
    if (size > 0)
        buf[ranges] = '\0';
    return (ssize_t)ranges;
}
