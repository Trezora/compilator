int main()
{
    int i = 5;
    int count = 0;
    do
    {
        count = count + 1;
        i = i - 1;
    } while (i > 0);
    do count = count + 10; while (0);
    return count;
}
