#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Функція перевірки наявності пари "SQ" або "QS"
int HasPair(const char* str)
{
    int i = 0;
    while (str[i + 1] != '\0')
    {
        if ((str[i] == 'S' && str[i + 1] == 'Q') || (str[i] == 'Q' && str[i + 1] == 'S'))
            return 1; // true
        i++;
    }
    return 0; // false
}

// Функція заміни всіх пар "SQ"/"QS" на "***"
void ReplacePairs(char* dest, const char* str)
{
    int i = 0;
    dest[0] = '\0'; // початково порожній рядок

    while (str[i] != '\0')
    {
        if (str[i + 1] != '\0' && ((str[i] == 'S' && str[i + 1] == 'Q') || (str[i] == 'Q' && str[i + 1] == 'S')))
        {
            strcat(dest, "***"); // додаємо "***"
            i += 2; // пропускаємо пару
        }
        else
        {
            int len = strlen(dest);
            dest[len] = str[i]; // додаємо символ
            dest[len + 1] = '\0';
            i++;
        }
    }
}

int main()
{
    char str[101];
    printf("Enter string: ");
    fgets(str, sizeof(str), stdin);

    // видаляємо символ нового рядка, якщо він є
    str[strcspn(str, "\n")] = '\0';

    if (HasPair(str))
        printf("There IS a pair 'SQ' or 'QS' in the string.\n");
    else
        printf("There is NO pair 'SQ' or 'QS' in the string.\n");

    // виділяємо пам'ять для нового рядка
    char* dest = (char*)malloc(strlen(str) * 3 + 1);
    if (!dest)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    ReplacePairs(dest, str);

    printf("Modified string: %s\n", dest);

    free(dest);
    return 0;
}
