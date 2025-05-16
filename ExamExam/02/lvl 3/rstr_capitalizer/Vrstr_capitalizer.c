/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rstr_capitalizer.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkiefer <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/19 21:16:53 by nkiefer           #+#    #+#             */
/*   Updated: 2024/12/19 23:09:07 by nkiefer          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int     main(int argc, char **argv)
{
        int     j = 1;

        while (j < argc)
        {
                int i = 0;
                while(argv[j][i])
                {
                        if (argv[j][i] >= 'A' && argv[j][i] <= 'Z')
                                argv[j][i] += 32;
                        if ((argv[j][i] >= 'a' && argv[j][i] <= 'z') && (argv[j][i + 1] == 32 || argv[j][i + 1] == 9 || argv[j][i + 1] == '\0' /* || argv[j][i + 1] == '.' || argv[j][i + 1] == ','*/))
                                argv[j][i] -= 32;
                        write(1, &argv[j][i++], 1);
                }
		write(1, "\n", 1);
                j++;
        }
        return (0);
}
