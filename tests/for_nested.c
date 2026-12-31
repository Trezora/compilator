int main()
{
    int count = 0;
    for (int i = 0; i < 5; i = i + 1)
        for (int j = 0; j <= i; j = j + 1)
            count = count + 1;
    int i = 100;
    return i + count;
}
