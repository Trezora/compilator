int main()
{
    int count = 0;
    for (int n = 2; n < 100; n = n + 1)
    {
        int prime = 1;
        int d = 2;
        while (d * d <= n && prime)
        {
            if (n % d == 0) prime = 0;
            d = d + 1;
        }
        count = count + prime;
    }
    return count;
}
