// Dans le FILS, AVANT exec : rediriger la sortie standard vers fdest
if (strlen(fdest) > 0) {                       // il y avait un "> fichier"
    int fd = open(fdest, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    //  ">>" : remplacer O_TRUNC par O_APPEND
    if (fd == -1) { perror(fdest); exit(1); }

    dup2(fd, STDOUT_FILENO);   // le descripteur 1 pointe maintenant sur le fichier
    close(fd);                 // fd ne sert plus : 1 suffit
    //  "2>" : dup2(fd, STDERR_FILENO)
}
execv(command, arg);           // ls écrit sur "1"... donc dans le fichier
perror("execv");
exit(EXIT_FAILURE);
