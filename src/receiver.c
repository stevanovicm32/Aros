#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include "ipc_common.h"

int main(void) {
    printf("Receiver proces (osnova) - još uvek ne prima prave poruke.\n");

    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        perror("shm_open");
        return EXIT_FAILURE;
    }

    if (ftruncate(shm_fd, sizeof(shared_message_t)) == -1) {
        perror("ftruncate");
        close(shm_fd);
        return EXIT_FAILURE;
    }

    shared_message_t *shm_ptr = mmap(NULL, sizeof(shared_message_t),
                                     PROT_READ | PROT_WRITE, MAP_SHARED,
                                     shm_fd, 0);
    if (shm_ptr == MAP_FAILED) {
        perror("mmap");
        close(shm_fd);
        return EXIT_FAILURE;
    }

    printf("Shared memory je uspešno postavljen u receiver procesu.\n");

    munmap(shm_ptr, sizeof(shared_message_t));
    close(shm_fd);

    return EXIT_SUCCESS;
}

