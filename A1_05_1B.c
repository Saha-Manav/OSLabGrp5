/***********************************************************************
*
* PROBLEM DEFINITION :------ Program to GET and SET the Environment variable and to know the use of getenv and setenv
system calls
*
* OUTPUT :-------
[be2353@localhost ~]$ gcc A1_05_1B.c
[be2353@localhost ~]$ ./a.out
Login Name= be2353
Home Directory= /home/usr/student/ug/yr23/be2353
Host Name= (null)
Computer Architecture= (null)
Screen= (null)
Default Printer= (null)
Command Paths= /usr/lib64/qt-3.3/bin:/usr/local/bin:/usr/bin:/usr/local/sbin:/usr/sbin:/home/usr/student/ug/yr23/be2353/.local/bin:/home/usr/student/ug/yr23/be2353/bin

FOO = 1
PAN = DA

***********************************************************************/

#include <stdio.h>
#include <stdlib.h>

int main() {
    
    char* loginName = getenv("USER");
    char* homeDir = getenv("HOME");
    char* hostName = getenv("HOST");
    char* archi = getenv("ARCH");
    char* disp = getenv("DISPLAY");
    char* printerr = getenv("PRINTER");
    char* path = getenv("PATH");

   
    printf("Login Name= %s\n", loginName);
    printf("Home Directory= %s\n", homeDir);
    printf("Host Name= %s\n", hostName);
    printf("Computer Architecture= %s\n", archi);
    printf("Screen= %s\n", disp);
    printf("Default Printer= %s\n", printerr);
    printf("Command Paths= %s\n\n", path);

    
    setenv("FOO", "1", 1);   
    setenv("PAN", "DA", 1);

    
    printf("FOO = %s\n", getenv("FOO"));
    printf("PAN = %s\n", getenv("PAN"));

    return 0;
}
