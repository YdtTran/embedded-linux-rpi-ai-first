/*
 * list_dir.c - Minimal "ls -l" built from opendir()/readdir()/lstat().
 *
 * Prints one line per directory entry: permission string, hard link
 * count, size in bytes, and name. Entries are printed in whatever order
 * readdir() returns them (unsorted), unlike ls(1) which sorts by default.
 *
 * Usage: list_dir <directory>
 */

#define _DEFAULT_SOURCE /* expose lstat() and S_ISSOCK() under -std=c99 */

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

static void perm_str(mode_t mode, char out[10])
{
	out[0] = (mode & S_IRUSR) ? 'r' : '-';
	out[1] = (mode & S_IWUSR) ? 'w' : '-';
	out[2] = (mode & S_IXUSR) ? 'x' : '-';
	out[3] = (mode & S_IRGRP) ? 'r' : '-';
	out[4] = (mode & S_IWGRP) ? 'w' : '-';
	out[5] = (mode & S_IXGRP) ? 'x' : '-';
	out[6] = (mode & S_IROTH) ? 'r' : '-';
	out[7] = (mode & S_IWOTH) ? 'w' : '-';
	out[8] = (mode & S_IXOTH) ? 'x' : '-';
	out[9] = '\0';
}

static char type_char(mode_t mode)
{
	if (S_ISDIR(mode))  return 'd';
	if (S_ISLNK(mode))  return 'l';
	if (S_ISCHR(mode))  return 'c';
	if (S_ISBLK(mode))  return 'b';
	if (S_ISFIFO(mode)) return 'p';
	if (S_ISSOCK(mode)) return 's';
	return '-';
}

int main(int argc, char *argv[])
{
	const char *dirpath;
	DIR *dirp;
	struct dirent *entry;
	char path[4096];
	struct stat sb;
	char perms[10];

	if (argc != 2) {
		fprintf(stderr, "Usage: %s directory\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	dirpath = argv[1];

	dirp = opendir(dirpath);
	if (dirp == NULL) {
		perror("opendir");
		exit(EXIT_FAILURE);
	}

	errno = 0;
	while ((entry = readdir(dirp)) != NULL) {
		snprintf(path, sizeof(path), "%s/%s", dirpath, entry->d_name);

		if (lstat(path, &sb) == -1) {
			perror("lstat");
			errno = 0;
			continue;
		}

		perm_str(sb.st_mode, perms);
		printf("%c%s %3ld %10lld %s\n",
		       type_char(sb.st_mode), perms,
		       (long)sb.st_nlink, (long long)sb.st_size,
		       entry->d_name);

		errno = 0;
	}
	if (errno != 0) {
		perror("readdir");
		closedir(dirp);
		exit(EXIT_FAILURE);
	}

	closedir(dirp);
	return 0;
}
