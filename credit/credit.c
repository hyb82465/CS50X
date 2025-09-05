#include <cs50.h>
#include <stdio.h>

int main(void)
{
    long long n = get_long("Number: ");
    long long m = n;
    int z;
    int sum = 0;

    while (n > 0)
    {
        sum += n / 10 % 10 * 2 / 10 + n / 10 % 10 * 2 % 10 + n % 10;
        n /= 100;
    }
    z = sum % 10;

    if (z == 0 && (m / 10000000000000 == 34 || m / 10000000000000 == 37))
    {
        printf("AMEX\n");
    }
    else if (z == 0 && ((m / 1000000000000 == 4) || (m / 1000000000000000 == 4)))
    {
        printf("VISA\n");
    }
    else if (z == 0 && m / 100000000000000 >= 51 && m / 100000000000000 <= 55)
    {
        printf("MASTERCARD\n");
    }
    else
    {
        printf("INVALID\n");
    }
}
