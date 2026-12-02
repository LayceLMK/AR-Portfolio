#include <fcntl.h>
#include <unistd.h>

// Pose (ou enlève) un verrou sur une zone du fichier fd
int lock_reg(int fd, int cmd, int type, off_t offset, int whence, off_t len) {
    struct flock lock;
    lock.l_type   = type;    // F_RDLCK (lecture), F_WRLCK (écriture), F_UNLCK
    lock.l_start  = offset;  // début de la zone, relatif à whence
    lock.l_whence = whence;  // SEEK_SET, SEEK_CUR ou SEEK_END
    lock.l_len    = len;     // nb d'octets (0 = jusqu'à la fin du fichier)
    return fcntl(fd, cmd, &lock);  // cmd : F_SETLK ou F_SETLKW
}

// F_SETLK  = NON bloquant : échoue tout de suite (-1, errno=EAGAIN/EACCES)
// F_SETLKW = bloquant (W = Wait) : attend que le verrou soit libre
#define read_lock(fd, o, w, l)   lock_reg(fd, F_SETLK,  F_RDLCK, o, w, l)
#define readw_lock(fd, o, w, l)  lock_reg(fd, F_SETLKW, F_RDLCK, o, w, l)
#define write_lock(fd, o, w, l)  lock_reg(fd, F_SETLK,  F_WRLCK, o, w, l)
#define writew_lock(fd, o, w, l) lock_reg(fd, F_SETLKW, F_WRLCK, o, w, l)
#define un_lock(fd, o, w, l)     lock_reg(fd, F_SETLK,  F_UNLCK, o, w, l)
