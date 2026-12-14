#include <ncurses.h>
#include <stdio.h>
#include <locale.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#define HEIGHT 10
#define WIDTH 40
#define Y (LINES - HEIGHT) / 2
#define X (COLS - WIDTH) / 2

const char *itens_menu_principal[] = {
    "0. Programas",
    "1. Configurações",
    "2. Iniciar interface gráfica",
    "3. Sair para o Bash",
    "4. Desligar o Computador",
    "5. Reiniciar o Computador"
};

const char *programas[] = {
    "0. NCDU",
    "1. MPV",
    "2. Links",
    "3. Htop",
    "4. TuxOS GAMING",
    "5. Voltar"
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
    init_pair(3, COLOR_BLUE, COLOR_WHITE);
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
    keypad(menu_principal, true);
    box(menu_principal, 0, 0);
    wrefresh(menu_principal);
    const uint8_t itens = 6;
    uint8_t selecionado = 0;
    int tecla;
    while(true) {
        mvwprintw(menu_principal, 0, 3, " MENU PRINCIPAL ");
        wrefresh(menu_principal);
        for(uint8_t i = 0; i < itens; i++) {
            if(i == selecionado) {
                wattron(menu_principal, COLOR_PAIR(3));
                mvwprintw(menu_principal, i + 2, 5, itens_menu_principal[i]);
                wattroff(menu_principal, COLOR_PAIR(3));
            } else {
                mvwprintw(menu_principal, i + 2, 5, itens_menu_principal[i]);
            }
        }
        tecla = wgetch(menu_principal);
        switch(tecla) {
            case KEY_DOWN:
                if(selecionado == itens - 1) {
                    selecionado = 0;
                } else {
                    selecionado++;
                }
                break;
            case KEY_UP:
                if(selecionado == 0) {
                    selecionado = itens - 1;
                } else {
                    selecionado--;
                }
                break;
            case '\n': case KEY_ENTER:
                if(selecionado == 6) {
                    endwin();
                    system("/usr/bin/reboot");
                }
                if(selecionado == 5) {
                    endwin();
                    system("/usr/bin/poweroff");
                }
                if(selecionado == 3) {
                    pid_t pid = fork();
                    if(pid >= 0) {
                        if(pid == 0) {
                            endwin();
                            execl("/usr/bin/bash", "bash", NULL);
                        } else {
                            wait(NULL);
                            endwin();
                            refresh();
                            keypad(stdscr, true);
                            keypad(menu_principal, true);
                            noecho();
                            curs_set(0);
                            clear();
                            refresh();
                            box(menu_principal, 0, 0);
                            touchwin(menu_principal);
                            wrefresh(menu_principal);
                        }
                    } else {
                        endwin();
                        printf("Erro ao iniciar o bash! \n");
                        return 1;
                    }
                }
                if(selecionado == 2) {
                    endwin();
                    system("/usr/bin/startx");
                    refresh();
                }
                if(selecionado == 0) {
                    bool continuar = true;
                    const uint8_t itens_apps = 6;
                    uint8_t selecionado_apps = 0;
                    werase(menu_principal);
                    wrefresh(menu_principal);
                    WINDOW *menu_apps = newwin(HEIGHT, WIDTH, Y, X);
                    box(menu_apps, 0, 0);
                    wbkgd(menu_apps, COLOR_PAIR(1));
                    mvwprintw(menu_apps, 0, 3, "SUBMENU PROGRAMAS");
                    wrefresh(menu_apps);
                    while (continuar) {
                            for(uint8_t i = 0; i < itens_apps; i++) {
                                if(i == selecionado_apps) {
                                    wattron(menu_apps, COLOR_PAIR(3));
                                    mvwprintw(menu_apps, i + 2, 5, programas[i]);
                                    wattroff(menu_apps, COLOR_PAIR(3));
                                } else {
                                    mvwprintw(menu_apps, i + 2, 5, programas[i]);
                                }
                                wrefresh(menu_apps);
                            }
                            keypad(menu_apps, true);
                            tecla = wgetch(menu_apps);
                            switch (tecla) {
                                case KEY_UP:
                                    if (selecionado_apps == 0) {
                                        selecionado_apps = (itens_apps - 1);
                                    } else {
                                        selecionado_apps--;
                                    }
                                    break;
                                case KEY_DOWN:
                                    if (selecionado_apps == (itens_apps - 1)) {
                                        selecionado_apps = 0;
                                    } else {
                                        selecionado_apps++;
                                    }
                                    break;
                                case '\n': case KEY_ENTER:
                                    if(selecionado_apps == 5) {
                                        continuar = false;
                                    }
                                    if(selecionado_apps == 0) {
                                        pid_t pid = fork();
                                        if(pid >= 0) {
                                            if (pid == 0) {
                                                endwin();
                                                execl("/usr/bin/bash", "bash", "/opt/tuxos/ncurses.sh", NULL);
                                            } else {
                                                wait(NULL);
                                                endwin();
                                                refresh();
                                                keypad(stdscr, true);
                                                keypad(menu_apps, true);
                                                noecho();
                                                curs_set(0);
                                                clear();
                                                refresh();
                                                box(menu_apps, 0, 0);
                                                touchwin(menu_apps);
                                                wrefresh(menu_apps);
                                            }
                                            
                                        } else {
                                            endwin();
                                            printf("Erro ao iniciar o programa\n");
                                            return 1;
                                        }
                                        if(selecionado_apps == 2) {
                                            endwin();
                                            printf("Em desenvolvimento");
                                            return 0;
                                        }
                                        if(selecionado_apps == 3) {
                                            endwin();
                                            printf("Em desenvolvimento");
                                            return 0;
                                        }
                                        if(selecionado_apps == 4) {
                                            endwin();
                                            printf("Em desenvolvimento (sou dev mais ferrado de todos)");
                                            return 0;
                                        }
                                    }
                                    break;
                                case 27:
                                    endwin();
                                    return 0;
                            }
                        }
                        endwin();
                        refresh();
                        keypad(stdscr, true);
                        keypad(menu_principal, true);
                        noecho();
                        curs_set(0);
                        clear();
                        refresh();
                        box(menu_principal, 0, 0);
                        touchwin(menu_principal);
                        wrefresh(menu_principal);
                    }
                break;
            case 27:
                endwin();
                return 0;
        }
    }
}