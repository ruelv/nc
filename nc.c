#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <unistd.h>

int
main(int argc, char **argv)
{
	int f, r;
	struct sockaddr_in a;
	fd_set s;
	char b;

	a.sin_family = AF_INET;
	a.sin_port = htons(atoi(argv[3]));
	inet_pton(AF_INET, argv[2], &a.sin_addr);
	f = socket(AF_INET, SOCK_STREAM, 0);
	if (*argv[1] == 'l') {
		bind(f, (struct sockaddr *)&a, sizeof(a));
		listen(f, 1);
		r = accept(f, 0, 0);
	} else {
		connect(f, (struct sockaddr *)&a, sizeof(a));
		r = f;
	}
	for (;;) {
		FD_ZERO(&s);
		FD_SET(0, &s);
		FD_SET(r, &s);
		select(r+1, &s, 0, 0, 0);
		f = FD_ISSET(0, &s) ? 0 : r;
		if (!read(f, &b, 1))
			break;
		write(f ? 1 : r, &b, 1);
	}
}
