int main()
{
    int i = 3;
    for (; i < 20;) i = i * 2;
    for (;;)
    {
        i = i + 1;
        if (i > 50) return i;
    }
}
