#include <stdio.h>
#include <stdlib.h>
#include <conio.h>  // Para _kbhit() e _getch() - Windows
#include <windows.h> // Para Sleep()
#include <time.h>

#define LARGURA 60
#define ALTURA 20
#define PISTA_LARGURA 30
#define PISTA_INICIO (LARGURA/2 - PISTA_LARGURA/2)

// Carro do jogador
int carroX = LARGURA/2;
int carroY = ALTURA - 2;

// Carros inimigos
typedef struct {
    int x;
    int y;
    int ativo;
} CarroInimigo;

CarroInimigo inimigos[5];

int pontuacao = 0;
int velocidade = 100; // ms por frame

// Protótipos
void gotoxy(int x, int y);
void desenharPista();
void desenharCarro(int x, int y);
void moverJogador();
void atualizarInimigos();
void verificarColisoes();
void desenharInterface();

int main() {
    system("cls");
    system("mode con cols=80 lines=25");
    srand(time(NULL));
    
    // Inicializar inimigos
    for(int i = 0; i < 5; i++) {
        inimigos[i].ativo = 0;
    }
    
    printf("\t\t=== CORRIDA NA ESTRADA ===\n");
    printf("\nPressione qualquer tecla para começar...");
    _getch();
    
    // Loop principal do jogo
    while(1) {
        desenharPista();
        desenharCarro(carroX, carroY);
        moverJogador();
        atualizarInimigos();
        verificarColisoes();
        desenharInterface();
        
        Sleep(velocidade);
    }
    
    return 0;
}

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void desenharPista() {
    // Desenhar bordas da pista
    for(int i = 0; i < ALTURA; i++) {
        gotoxy(PISTA_INICIO, i);
        printf("|");
        gotoxy(PISTA_INICIO + PISTA_LARGURA - 1, i);
        printf("|");
    }
    
    // Desenhar linhas centrais da pista
    static int linhaOffset = 0;
    linhaOffset = (linhaOffset + 1) % 3;
    
    for(int i = linhaOffset; i < ALTURA; i += 3) {
        gotoxy(PISTA_INICIO + PISTA_LARGURA/2, i);
        printf(" ");
    }
}

void desenharCarro(int x, int y) {
    gotoxy(x, y);
    printf("V");
    gotoxy(x-1, y);
    printf(" ");
    gotoxy(x+1, y);
    printf(" ");
}

void moverJogador() {
    if(_kbhit()) {
        char tecla = _getch();
        switch(tecla) {
            case 'a':
            case 'A':
                if(carroX > PISTA_INICIO + 2) carroX--;
                break;
            case 'd':
            case 'D':
                if(carroX < PISTA_INICIO + PISTA_LARGURA - 2) carroX++;
                break;
            case 'q':
            case 'Q':
                gotoxy(0, ALTURA);
                printf("\nFim de jogo! Pontuação final: %d\n", pontuacao);
                exit(0);
        }
    }
}

void atualizarInimigos() {
    static int tempoEntreInimigos = 0;
    tempoEntreInimigos++;
    
    // Criar novos inimigos
    if(tempoEntreInimigos > 15) {
        tempoEntreInimigos = 0;
        for(int i = 0; i < 5; i++) {
            if(!inimigos[i].ativo) {
                inimigos[i].x = PISTA_INICIO + (rand() % (PISTA_LARGURA - 4)) + 2;
                inimigos[i].y = 1;
                inimigos[i].ativo = 1;
                break;
            }
        }
    }
    
    // Mover inimigos existentes
    for(int i = 0; i < 5; i++) {
        if(inimigos[i].ativo) {
            // Apagar inimigo antigo
            gotoxy(inimigos[i].x, inimigos[i].y);
            printf(" ");
            
            inimigos[i].y++;
            
            // Desenhar novo inimigo
            if(inimigos[i].y < ALTURA) {
                gotoxy(inimigos[i].x, inimigos[i].y);
                printf("^");
            } else {
                inimigos[i].ativo = 0;
                pontuacao += 10;
            }
        }
    }
}

void verificarColisoes() {
    for(int i = 0; i < 5; i++) {
        if(inimigos[i].ativo) {
            if(inimigos[i].y == carroY && 
               (inimigos[i].x == carroX || 
                inimigos[i].x == carroX - 1 || 
                inimigos[i].x == carroX + 1)) {
                gotoxy(0, ALTURA);
                printf("\n*** COLISÃO! GAME OVER ***\n");
                printf("Pontuação final: %d\n", pontuacao);
                printf("Pressione qualquer tecla para sair...");
                _getch();
                exit(0);
            }
        }
    }
}

void desenharInterface() {
    gotoxy(0, ALTURA);
    printf("Pontuação: %d  |  Use A e D para mover  |  Q para sair", pontuacao);
}