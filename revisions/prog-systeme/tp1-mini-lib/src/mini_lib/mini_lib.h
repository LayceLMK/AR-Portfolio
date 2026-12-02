/* mini_lib.h RECONSTITUÉ d'après le sujet (le vrai est fourni et ne se modifie pas).
   Si un type diffère chez toi, garde celui de TON mini_lib.h. */
#ifndef MINI_LIB_H
#define MINI_LIB_H
#include <stddef.h>
#include <sys/types.h>

#define BUF_SIZE 1024
#define IOBUFFER_SIZE 2048
#define MINI_EOF (-1)

typedef struct MYFILE {
    int fd;
    char *buffer_read;
    ssize_t ind_read;
    ssize_t lus;
    char *buffer_write;
    ssize_t ind_write;
    char mode;
    struct MYFILE *next;
} MYFILE;

/* mémoire */
void *mini_calloc(size_t size_element, size_t number_element);
void mini_free(void *ptr);
void mini_exit(int code);
/* affichage et chaînes */
void mini_printf(const char *msg);
int mini_flush_stdout(void);
ssize_t mini_scanf(char *buffer, size_t size_buffer);
void *mini_memset(void *dst, int c, size_t n);
size_t mini_strlen(const char *s);
int mini_strcmp(const char *s1, const char *s2);
int mini_strncmp(const char *s1, const char *s2, size_t n);
void *mini_memcpy(void *dst, const void *src, size_t n);
size_t mini_strlcpy(char *dst, const char *src, size_t size);
const char *mini_strstr(const char *meule, const char *aiguille);
size_t mini_itoa(long valeur, char *buf, size_t taille);
int mini_atoi(const char *s, long *resultat);
void mini_perror(const char *message);
/* fichiers */
int mini_write_all(int fd, const void *buf, size_t n);
MYFILE *mini_fopen(const char *file, char mode);
ssize_t mini_fread(void *buffer, size_t size_element, size_t number_element, MYFILE *file);
ssize_t mini_fwrite(const void *buffer, size_t size_element, size_t number_element, MYFILE *file);
int mini_fflush(MYFILE *file);
int mini_fclose(MYFILE *file);
int mini_fputc(MYFILE *file, char c);
int mini_fgetc(MYFILE *file);
ssize_t mini_getline(MYFILE *file, char *buf, size_t size);
#endif
