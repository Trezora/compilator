int main()
{
    int x = 1;
    {
        int x = 20;
        x = x + 1;
        { int y = x; x = y * 2; }
    }
    int y = 5;
    return x * 10 + y;
}
