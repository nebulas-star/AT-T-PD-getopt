/* 
 * SPDX-FileCopyrightText: 1979 Aaron S. Cohen
 * SPDX-FileCopyrightText: 2026 Nebulas Astra <https://github.com/nebulas-star>
 * SPDX-License-Identifier: CC0-1.0
 * 
 * This source code is edited from AT&T public domain getpot(3), which was released at the 1985 UniForum conference in Dallas, Texas.
 *
 * The original version is writing in K&R C; just edit it to ANSI C for morden compiler.
 */

#ifndef __ATandT_PD_GETOPT__
#define __ATandT_PD_GETOPT__

#include <stdio.h>
#include <string.h>

static int   opterr = 1;
static int   optind = 1;
static int   optopt;
static char *optarg;

int getopt(int argc, char *argv[], char *opts)
{
    static int sp = 1;
    register int c;
    register char *cp;

    if(sp == 1){
        if(optind >= argc || argv[optind][0] != '-' || argv[optind][1] == '\0')
            return EOF;
        else if(strcmp(argv[optind], "--") == NULL) {
            optind++;
            return EOF;
        }
	}
    optopt = c = argv[optind][sp];
    if(c == ':' || (cp=strchr(opts, c)) == NULL) {
        fprintf(stderr, ": illegal option -- %c\n", c);
        if(argv[optind][++sp] == '\0') {
            optind++;
            sp = 1;
        }
        return '?';
    }
    if(*++cp == ':') {
        if(argv[optind][sp+1] != '\0'){
            optarg = &argv[optind++][sp+1];
		}
        else if(++optind >= argc) {
            fprintf(stderr, ": option requires an argument -- %c\n", c);
            sp = 1;
            return '?';
        } else {
            optarg = argv[optind++];
		}
        sp = 1;
    } else {
        if(argv[optind][++sp] == '\0') {
            sp = 1;
            optind++;
        }
        optarg = NULL;
    }
    return c;
}

#endif // __ATandT_PD_GETOPT__