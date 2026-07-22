/*
 * atomic_append.c - Demonstrate the race condition that O_APPEND fixes.
 *
 * Usage: atomic_append <file> <num-bytes> [x]
 *
 * Without a 3rd argument, the file is opened with O_APPEND: every write()
 * atomically seeks to EOF before writing, so concurrent writers never
 * clobber each other's data.
 *
 * With a 3rd argument, O_APPEND is omitted and each write is preceded by
 * an explicit lseek(fd, 0, SEEK_END). Two separate system calls give the
 * scheduler a window to interleave two processes, causing lost data.
 */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	int fd, flags;
	long i, num_bytes;
	char byte = 'x';

	if (argc < 3) {
		fprintf(stderr, "Usage: %s file num-bytes [x]\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	num_bytes = atol(argv[2]);

	flags = O_WRONLY | O_CREAT;
	flags |= (argc > 3) ? 0 : O_APPEND;

	fd = open(argv[1], flags, 0644);
	if (fd == -1) {
		perror("open");
		exit(EXIT_FAILURE);
	}

	for (i = 0; i < num_bytes; i++) {
		if (argc > 3)
			lseek(fd, 0, SEEK_END);
		if (write(fd, &byte, 1) != 1) {
			perror("write");
			exit(EXIT_FAILURE);
		}
	}

	if (close(fd) == -1) {
		perror("close");
		exit(EXIT_FAILURE);
	}
	return 0;
}
