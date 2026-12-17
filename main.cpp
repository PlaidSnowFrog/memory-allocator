#include <cstddef>
#include <cstdlib>
#include <sys/mman.h>
#include <unistd.h>

int main(void) {
	std::size_t page_size = sysconf(_SC_PAGESIZE);
	std::size_t size = page_size * 16;
	int fd;

	void* mem = mmap(mem, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (mem == MAP_FAILED) {
		exit(EXIT_FAILURE);
	}


	return 0;
}