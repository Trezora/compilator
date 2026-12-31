int main()
{
    int a = 1;
    int b = 0;
    int c = 7;
    if (a)
        if (b) c = 1;
        else c = 2;
    if (!a)
    {
        if (c == 2) c = 50;
    }
    else
    {
        int c = 9;
        b = c;
    }
    return b * 10 + c;
}
