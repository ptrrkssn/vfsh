# Makefile for vfsh

CFLAGS=-O -g

vfsh: vfsh.o
	$(CC) -o vfsh vfsh.o

vfsh.o: vfsh.c Makefile


distclean clean:
	-rm -f *~ \# core *.o vfsh

push: distclean
	git add -A && git commit -a && git push
