#include "main.h"
#include <stdio.h>

/**
 * close_file - Closes a file descriptor or exits on failure
 * @fd: File descriptor to close
 */
void close_file(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copy_data - Copies bytes between open file descriptors
 * @from: Source descriptor
 * @to: Destination descriptor
 * @source: Source filename
 * @dest: Destination filename
 */
void copy_data(int from, int to, char *source, char *dest)
{
	char buffer[1024];
	ssize_t count, written, offset;

	while ((count = read(from, buffer, sizeof(buffer))) > 0)
	{
		offset = 0;
		while (offset < count)
		{
			written = write(to, buffer + offset, count - offset);
			if (written <= 0)
			{
				dprintf(STDERR_FILENO, "Error: Can't write to %s\n", dest);
				exit(99);
			}
			offset += written;
		}
	}
	if (count == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", source);
		exit(98);
	}
}

/**
 * main - Copies the contents of one file to another
 * @argc: Argument count
 * @argv: Argument vector
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	int from, to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
	from = open(argv[1], O_RDONLY);
	if (from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}
	to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		exit(99);
	}
	copy_data(from, to, argv[1], argv[2]);
	close_file(from);
	close_file(to);
	return (0);
}
