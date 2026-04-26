#include <errno.h>
#include <stdio.h>
#include <sys/inotify.h>
#include <unistd.h>

int main() {
  int inotify_fd = inotify_init();
  if (inotify_fd == -1) {
    printf("Inotify init failed with %d status code\n", errno);
    return 1;
  }

  int wd = inotify_add_watch(inotify_fd, "./", IN_OPEN | IN_DELETE);
  if (wd == -1) {
    printf("Inotify add watch failed with %d status code\n", errno);
    return 2;
  }

  char buf[4096] __attribute__((aligned(__alignof__(struct inotify_event))));
  const struct inotify_event *event;
  while (1) {
    int n = read(inotify_fd, buf, sizeof(buf) / sizeof(char));
    if (n == 0) {
      printf("EOF\n");
      break;
    }

    if (n == -1) {
      printf("Read error: %d\n", errno);
      break;
    }

    char *ptr;
    for (char *ptr = buf; ptr < buf + n; ptr += sizeof(struct inotify_event) + event->len) {
      event = (const struct inotify_event *)buf;

      if (event->mask & IN_OPEN) {
        printf("OPEN: ");
      } else if (event->mask & IN_DELETE) {
        printf("Delete: ");
      }

      if (event->len > 0) {
        printf("%s\n", event->name);
      } else {
        printf("\n");
      }
    }
  }

  printf("Inotify instance with id: %d\n", inotify_fd);
  printf("Watch fd: %d\n", wd);

  inotify_rm_watch(inotify_fd, wd);

  close(inotify_fd);

  return 0;
}
