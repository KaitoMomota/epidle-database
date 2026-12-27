int add(int a, int b)
{
    __asm__ ("addl %1, %0" : "+r" (a) : "r" (b));
    return (a);
}
