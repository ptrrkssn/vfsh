/*
** vfsh.c - for the really random among us
**
** Copyright (c) 1999-2025 Peter Eriksson <pen@lysator.liu.se>
**
** Version: 1.0.1
**
**
** BSD 3-Clause License
**
** Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are met:
**
** 1. Redistributions of source code must retain the above copyright notice, this
**    list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above copyright notice,
**    this list of conditions and the following disclaimer in the documentation
**    and/or other materials provided with the distribution.
**
** 3. Neither the name of the copyright holder nor the names of its
**    contributors may be used to endorse or promote products derived from
**    this software without specific prior written permission.
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
** AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
** IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
** FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
** DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
** SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
** CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
** OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
** OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>

static char *shells[] = {
    "/bin/sh",
    "/bin/csh",
    "/bin/ksh",
    "/bin/tcsh",
    "/bin/bash",
    "/bin/zsh",
    "/usr/local/bin/tcsh",
    "/usr/local/bin/bash",
    "/usr/local/bin/zsh"
};

int f_verbose = 0;


int
main(int argc,
     char *argv[]) {
    int i, j;
    char shn[256];
    int is_login = (argv[0] && argv[0][0] == '-');
    char *shp, *cp;
    unsigned int attempt = 0;


    for (i = 1; i < argc && argv[i][0] == '-'; i++) {
        for (j = 1; argv[i][j]; j++) {
            switch (argv[i][j]) {
            case 'h':
                printf("Usage: %s [-[hv]] <shell args>\n", argv[0]);
                exit(0);

            case 'v':
                ++f_verbose;
                break;

            case '-':
                ++i;
                goto LastArg;

            default:
                fprintf(stderr, "%s: Error: -%c: Invalid switch\n",
                        argv[0], argv[i][j]);
                exit(1);
            }
        }
    }

 LastArg:

    srand((unsigned int) time(NULL));
    do {
	shp = shells[((unsigned int) rand()) %
		    (sizeof(shells)/sizeof(shells[0]))];

	cp = strrchr(shp, '/');
	if (is_login)
	    shn[0] = '-';
	strcpy(shn+is_login, cp ? cp+1 : shp);

        argv[i-2] = shn;
        if (f_verbose)
            fprintf(stderr, "[%s, i=%d, A[%d]=%s]\n", shn, i, i, argv[i]);

	execv(shp, argv+i-1);
    } while (errno == ENOENT && attempt++ < 16);

    fprintf(stderr, "vfsh: execv(\"%s\"): %s\n",
	    shp, strerror(errno));
    exit(1);
}
