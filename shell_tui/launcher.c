#include <ncurses.h>
#include <stdio.h>
#include <locale.h>
#include <stdint.h>
#define HEIGHT 10
#define WIDTH 40
#define Y (LINES - HEIGHT) / 2
#define X (COLS - WIDTH) / 2

const char *itens_menu_principal[] = {
    "1. Programas",
    "2. Configurações",
    "3. Iniciar interface gráfica",
    "4. Sair para o TTY",
    "5. Desligar o Computador",
    "6. Reiniciar o Computador"
};

const char *programas[] = {
    "1. NCDU",
    "2. MPV",
    "3. Links",
};

int init_colors() {
    if (has_colors() == FALSE) {
        endwin();
        printf("Seu terminal não suporta cores. \n");
        return 1;
    }
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLUE);
    init_pair(2, COLOR_WHITE, COLOR_BLACK);
    return 0;
}

int main() {
    setlocale(LC_ALL, "");
    initscr();
    noecho();
    keypad(stdscr, true);
    curs_set(0);
    {
        int erro = init_colors();
        if (erro == 1) {
            return 1;
        }
    }
    bkgd(COLOR_PAIR(2));
    mvprintw(3, 5, "Bem vindo ao Shell TUI do TUX OS");
    mvprintw(5, 5, "Pressione qualquer tecla para continuar...");
    refresh();
    getch();
    erase();
    refresh();
    WINDOW *menu_principal = newwin(HEIGHT, WIDTH, Y, X);
    wbkgd(menu_principal, COLOR_PAIR(1));
    box(menu_principal, 0, 0);
    wrefresh(menu_principal);
    uint8_t itens = 6;
    uint8_t selecionado = 0;
    int tecla;
    while(true) {
        mvwprintw(menu_principal, 0, 3, " MENU PRINCIPAL ");
        wrefresh(menu_principal);
        getch();
        if(selecionado == 4) {
            endwin();
            return 0;
        }
    }
}