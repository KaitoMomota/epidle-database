#ifdef __linux__
#include <unistd.h>
#endif

void print_char(char c)
{
    write(1, &c, 1);
}
