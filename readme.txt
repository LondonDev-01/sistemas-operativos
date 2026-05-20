========================================================
  tarea — Taller 1, Sistemas Operativos 2026
  Prof. Juan Felipe González Saavedra
========================================================

REQUISITOS
----------
- GCC (gcc >= 9)
- Sistema Unix/Linux

COMPILACIÓN
-----------
Opción 1 (con Makefile):
  $ make

Opción 2 (manual):
  $ gcc -Wall -Wextra -pedantic -std=c11 -o tarea tarea.c

EJECUCIÓN
---------
  $ ./tarea

CARACTERÍSTICAS IMPLEMENTADAS
------------------------------
  1. Prompt personalizado con PID del proceso shell.
     Llamada a sistema: write(2), getpid(2)

  2. Lectura de comandos desde teclado con soporte de
     número indeterminado de argumentos.
     Llamada a sistema: read(2)

  3. Comando "exit" para terminar la shell.
     (sin llamada a sistema extra; el loop principal retorna)

  4. Manejo de comandos inexistentes: se muestra el error
     correspondiente (errno) y la shell continúa.
     Llamadas a sistema: execvp(3), _exit(2)

  5. Si se presiona Enter sin comando, se vuelve a mostrar
     el prompt (sin llamada a sistema extra).

  6. Ejecución en foreground mediante fork()/execvp()/waitpid().
     Llamadas a sistema: fork(2), execvp(3), waitpid(2)

EJEMPLOS DE USO
---------------
  [myshell 1234]$ ls -la
  [myshell 1234]$ echo Hola Mundo
  [myshell 1234]$ cat /etc/hostname
  [myshell 1234]$ comando_inexistente
  myshell: comando_inexistente: No such file or directory
  [myshell 1234]$ exit
  Saliendo de myshell. ¡Hasta luego!

LIMPIAR BINARIO
---------------
  $ make clean
