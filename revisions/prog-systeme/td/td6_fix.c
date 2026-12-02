// Solution exo 3 : pwrite / pread prennent l'offset en paramètre
// et ne touchent PAS à l'offset partagé -> plus d'interférence
if (pid == 0) {                       // fils
    pwrite(fd, "foo", 3, 3);          // écrit à l'offset 3
    sleep(2);
    pread(fd, buf, 3, 3);             // relit à l'offset 3
} else {                              // père
    pwrite(fd, "bar", 3, 3);
    sleep(1);
    pread(fd, buf, 3, 3);
}
// Il reste une course (qui écrit en dernier ?) -> ajouter un verrou
// fcntl (TD5) autour de "écrire + relire" pour la rendre atomique.
