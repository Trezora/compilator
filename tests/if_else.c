int main()
{
    int x = 4;
    int result;
    if (x % 2 == 0)
    {
        result = x * 2;
        x = 1;
    }
    else
    {
        result = 100;
    }
    return result * 10 + x;
}
