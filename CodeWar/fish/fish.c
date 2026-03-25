#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>

void configure_terminal(struct termios *old_settings) {
    struct termios new_settings;
    tcgetattr(0, old_settings); // Sauvegarde les anciens réglages
    new_settings = *old_settings;
    new_settings.c_lflag &= ~(ICANON | ECHO); // Désactive le mode canonique et l'écho
    new_settings.c_cc[VMIN] = 1; // Attend au moins 1 caractère
    new_settings.c_cc[VTIME] = 0; // Pas de timeout
    tcsetattr(0, TCSANOW, &new_settings); // Applique les nouveaux réglages
}

void restore_terminal(struct termios *old_settings) {
    tcsetattr(0, TCSANOW, old_settings); // Rétablit les anciens réglages
}

void clear_screen() {
    printf("\033[2J"); // Efface l'écran
    printf("\033[H");  // Place le curseur en haut à gauche
}

int main() {
    struct termios old_settings;
    configure_terminal(&old_settings);

    int x = 10, y = 10; // Position initiale du poisson
    char c;

    clear_screen();
    printf("\033[%d;%dH🐟\n", y, x); // Affiche le poisson à la position (y, x)

    while (1) {
        c = getchar(); // Lit une touche

        // Déplace le poisson selon la touche pressée
        switch (c) {
            case 'q': // Quitter
                restore_terminal(&old_settings);
                clear_screen();
                return 0;
            case 27: // Touche spéciale (flèches)
                getchar(); // Lit le '['
                switch (getchar()) {
                    case 'A': // Flèche haut
                        y = (y > 1) ? y - 1 : 1;
                        break;
                    case 'B': // Flèche bas
                        y = (y < 20) ? y + 1 : 20;
                        break;
                    case 'C': // Flèche droite
                        x = (x < 40) ? x + 1 : 40;
                        break;
                    case 'D': // Flèche gauche
                        x = (x > 1) ? x - 1 : 1;
                        break;
                }
                clear_screen();
                printf("\033[%d;%dH🐟\n", y, x); // Réaffiche le poisson
                break;
        }
    }

    return 0;
}

