#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int is_all_alphabetic(string key);
int is_no_repeated(string key);

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Usage ./substitution key\n");
        return 1;
    }

    if (strlen(argv[1]) != 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }

    if (is_all_alphabetic(argv[1]))
    {
        printf("Key must only contain alphabetic characters.\n");
        return 1;
    }

    if (is_no_repeated(argv[1]))
    {
        printf("Key must not contain repeated characters.\n");
        return 1;
    }

    string plaintext = get_string("plaintext: ");

    int len = strlen(plaintext);
    char ciphertext[len + 1];
    ciphertext[len] = '\0';

    char key[27];
    for (int i = 0; argv[1][i] != '\0'; i++)
    {
        key[i] = tolower(argv[1][i]);
    }
    key[26] = '\0';

    for (int i = 0; i < len; i++)
    {
        if (isalpha(plaintext[i]))
        {
            if (islower(plaintext[i]))
            {
                int index = plaintext[i] - 'a';
                ciphertext[i] = key[index];
            }
            else
            {
                int index = plaintext[i] - 'A';
                ciphertext[i] = toupper(key[index]);
            }
        }
        else
        {
            ciphertext[i] = plaintext[i];
        }
    }

    printf("ciphertext: %s\n", ciphertext);
}

int is_all_alphabetic(string key)
{
    for (int i = 0; key[i] != '\0'; i++)
    {
        if (!isalpha(key[i]))
        {
            return 1;
        }
    }
    return 0;
}

int is_no_repeated(string key)
{
    for (int i = 0; key[i] != '\0'; i++)
    {
        for (int j = i + 1; key[j] != '\0'; j++)
        {
            if (tolower(key[i]) == tolower(key[j]))
            {
                return 1;
            }
        }
    }
    return 0;
}
