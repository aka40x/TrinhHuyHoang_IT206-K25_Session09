#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define TOTAL_QUESTIONS 10
#define PLAY_QUESTIONS 5
#define MAX_NAME 50
#define MAX_INPUT 20
#define MAX_LINE 100

// ===== Struct cau hoi =====
typedef struct {
    char question[200];
    char options[4][100];
    char correct;
} Question;

// ===== Struct nguoi choi =====
typedef struct {
    char name[MAX_NAME];
    int score;
} Player;

// ===== Ngan hang cau hoi =====
Question bank[TOTAL_QUESTIONS] = {
    {"Agent nao co kha nang hoi mau cho dong doi",
     {"Jett", "Sage", "Phoenix", "Reyna"}, 'B'},
    {"Vu khi nao co gia cao nhat trong Valorant",
     {"Phantom", "Vandal", "Operator", "Spectre"}, 'C'},
    {"Doi nao thang round khi dat Spike va cho no thanh cong",
     {"Defender", "Attacker", "Doi nhieu mang hon", "Doi con nhieu nguoi hon"}, 'B'},
    {"Agent nao co ky nang dich chuyen (teleport)",
     {"Omen", "Brimstone", "Breach", "Killjoy"}, 'A'},
    {"Mot tran dau xep hang Valorant can thang bao nhieu round",
     {"10", "11", "12", "13"}, 'D'},
    {"Vu khi nao sau day la sung ngan (pistol)",
     {"Sheriff", "Bulldog", "Guardian", "Marshal"}, 'A'},
    {"Agent nao chuyen dat bay va phong thu khu vuc",
     {"Jett", "Sova", "Killjoy", "Neon"}, 'C'},
    {"Ultimate cua Sova dung de lam gi",
     {"Hoi mau", "Ban xuyen tuong gay sat thuong lon", "Dich chuyen", "Dat bay"}, 'B'},
    {"Map nao sau day co 3 site dat Spike",
     {"Haven", "Ascent", "Bind", "Split"}, 'A'},
    {"Agent nao co ky nang tao tuong lua",
     {"Viper", "Sage", "Brimstone", "Phoenix"}, 'D'}
};

// ===== Nhap ten nguoi choi =====
void inputPlayerName(Player *p) {
    printf("Nhap ten nguoi choi: ");
    fgets(p->name, MAX_NAME, stdin);
    p->name[strcspn(p->name, "\n")] = '\0';
}

// ===== In cau hoi =====
void printQuestion(Question q, int num) {
    printf("\nCau %d: %s\n", num, q.question);
    printf("A. %s\n", q.options[0]);
    printf("B. %s\n", q.options[1]);
    printf("C. %s\n", q.options[2]);
    printf("D. %s\n", q.options[3]);
}

// ===== Nhap dap an =====
char inputAnswer() {
    char ans;
    printf("Dap an (A-D): ");
    scanf(" %c", &ans);
    while(getchar() != '\n'); // Xoa bo dem stdin
    return toupper(ans);
}

// ===== Choi game =====
int playGame() {
    int used[TOTAL_QUESTIONS] = {0};
    int score = 0;
    srand(time(NULL));

    for (int i = 0; i < PLAY_QUESTIONS; i++) {
        int idx;
        do {
            idx = rand() % TOTAL_QUESTIONS;
        } while (used[idx]);

        used[idx] = 1;

        printQuestion(bank[idx], i+1);
        char answer = inputAnswer();

        if (answer == bank[idx].correct) {
            printf("DUNG\n");
            score++;
        } else {
            printf("SAI! Dap an dung: %c\n", bank[idx].correct);
        }
    }
    return score;
}

// ===== Luu BXH =====
void saveRanking(Player p) {
    FILE *f = fopen("ranking.txt", "a");
    if(!f) return;
    fprintf(f, "%s|%d\n", p.name, p.score); // dung | lam phan cach
    fclose(f);
}

// ===== Hien thi BXH =====
void showRanking() {
    FILE *f = fopen("ranking.txt", "r");
    char line[MAX_LINE];
    char name[MAX_NAME];
    int score;

    printf("\n===== BANG XEP HANG =====\n");
    if(!f) {
        printf("Chua co du lieu\n");
        return;
    }

    while(fgets(line, sizeof(line), f)) {
        char *sep = strchr(line, '|');
        if(sep) {
            *sep = '\0'; // cat ten
            strcpy(name, line);
            score = atoi(sep + 1);
            printf("%s - %d diem\n", name, score);
        }
    }
    fclose(f);
}

// ===== Validate menu choice =====
int getMenuChoice() {
    char input[MAX_INPUT];

    while(1) {
        printf("\nChon chuc nang (1-2, 0 de thoat): ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = '\0';

        if(strlen(input) == 0) {
            printf("Khong duoc de trong\n");
            continue;
        }

        int valid = 1;
        for(int i=0; i<strlen(input); i++) {
            if(isspace(input[i])) valid = 0;
        }
        if(!valid) {
            printf("Khong duoc chua dau cach\n");
            continue;
        }

        if(strlen(input)==1 && isdigit(input[0])) {
            int choice = input[0]-'0';
            if(choice>=0 && choice<=2) return choice;
        }

        printf("Lua chon khong hop le\n");
    }
}

// ===== Menu =====
void menu() {
    int choice;
    Player player;

    while(1) {
        printf("\n===== MENU QUIZ VALORANT =====\n");
        printf("1. Choi game\n");
        printf("2. Xem bang xep hang\n");
        printf("0. Thoat\n");

        choice = getMenuChoice();

        if(choice == 1) {
            inputPlayerName(&player);
            player.score = playGame();
            printf("\nTong diem cua %s: %d / %d\n", player.name, player.score, PLAY_QUESTIONS);
            saveRanking(player);
        } else if(choice == 2) {
            showRanking();
        } else if(choice == 0) {
            printf("Tam biet\n");
            break;
        }
    }
}

// ===== Ham main =====
int main() {
    menu();
    return 0;
}

