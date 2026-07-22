/*
 * file_stat.c - Display file attributes retrieved via stat()/lstat(),
 * similar in spirit to the stat(1) command and TLPI's t_stat.c.
 *
 * Usage: file_stat [-l] <pathname>
 *   -l   use lstat() instead of stat() (don't dereference symlinks)
 */

#define _DEFAULT_SOURCE /* expose major()/minor() from <sys/types.h> */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>

static const char *file_type_str(mode_t mode)
{
	switch (mode & S_IFMT) {
	case S_IFREG:  return "regular file";
	case S_IFDIR:  return "directory";
	case S_IFCHR:  return "character device";
	case S_IFBLK:  return "block device";
	case S_IFLNK:  return "symbolic link";
	case S_IFIFO:  return "FIFO or pipe";
	case S_IFSOCK: return "socket";
	default:       return "unknown";
	}
}

/* Build an ls(1)-style permission string, e.g. "rwxr-xr-x" */
static void perm_str(mode_t mode, char out[10])
{
	out[0] = (mode & S_IRUSR) ? 'r' : '-';
	out[1] = (mode & S_IWUSR) ? 'w' : '-';
	out[2] = (mode & S_IXUSR) ? ((mode & S_ISUID) ? 's' : 'x')
				   : ((mode & S_ISUID) ? 'S' : '-');
	out[3] = (mode & S_IRGRP) ? 'r' : '-';
	out[4] = (mode & S_IWGRP) ? 'w' : '-';
	out[5] = (mode & S_IXGRP) ? ((mode & S_ISGID) ? 's' : 'x')
				   : ((mode & S_ISGID) ? 'S' : '-');
	out[6] = (mode & S_IROTH) ? 'r' : '-';
	out[7] = (mode & S_IWOTH) ? 'w' : '-';
	out[8] = (mode & S_IXOTH) ? ((mode & S_ISVTX) ? 't' : 'x')
				   : ((mode & S_ISVTX) ? 'T' : '-');
	out[9] = '\0';
}

static void display_stat(const struct stat *sb)
{
	char perms[10];
	perm_str(sb->st_mode, perms);

	printf("File type:              %s\n", file_type_str(sb->st_mode));
	printf("I-node number:          %lld\n", (long long)sb->st_ino);
	printf("Mode:                   %lo (%s)\n",
	       (unsigned long)sb->st_mode, perms);
	printf("Number of hard links:   %ld\n", (long)sb->st_nlink);
	printf("Ownership:              UID=%ld GID=%ld\n",
	       (long)sb->st_uid, (long)sb->st_gid);
	printf("File size:              %lld bytes\n", (long long)sb->st_size);
	printf("Optimal I/O block size: %ld bytes\n", (long)sb->st_blksize);
	printf("512B blocks allocated:  %lld\n", (long long)sb->st_blocks);
	printf("Last file access:       %s", ctime(&sb->st_atime));
	printf("Last file modification: %s", ctime(&sb->st_mtime));
	printf("Last status change:     %s", ctime(&sb->st_ctime));
}

int main(int argc, char *argv[])
{
	struct stat sb;
	int use_lstat = 0;
	int arg_idx = 1;

	if (argc > 1 && strcmp(argv[1], "-l") == 0) {
		use_lstat = 1;
		arg_idx = 2;
	}

	if (arg_idx >= argc) {
		fprintf(stderr, "Usage: %s [-l] pathname\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	if (use_lstat) {
		if (lstat(argv[arg_idx], &sb) == -1) {
			perror("lstat");
			exit(EXIT_FAILURE);
		}
	} else {
		if (stat(argv[arg_idx], &sb) == -1) {
			perror("stat");
			exit(EXIT_FAILURE);
		}
	}

	display_stat(&sb);
	return 0;
}
