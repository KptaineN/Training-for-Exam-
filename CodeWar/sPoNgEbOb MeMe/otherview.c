#include <unistd.h>

int is_lower(char c)
{
    return (c >= 'a' && c <= 'z');
}

int is_upper(char c)
{
    return (c >= 'A' && c <= 'Z');
}

int is_alpha(char c)
{
    return (is_lower(c) || is_upper(c));
}

void boby(char *str)
{
    int i = 0;
    int toggle = 1;

    while (str[i])
    {
        if (is_alpha(str[i]))
        {
            char c;

            if (toggle)
            {
                // Mettre en majuscule si ce n’est pas déjà le cas
                if (is_lower(str[i]))
                    c = str[i] - 32;
                else
                    c = str[i];
            }
            else
            {
                // Mettre en minuscule si ce n’est pas déjà le cas
                if (is_upper(str[i]))
                    c = str[i] + 32;
                else
                    c = str[i];
            }

            write(1, &c, 1);
            toggle = !toggle; // Inverse le toggle (1 -> 0, 0 -> 1)
        }
        else
        {
            write(1, &str[i], 1); // Imprime tel quel
        }

        i++;
    }
}

