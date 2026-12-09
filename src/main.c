/*تمامی کامنت ها توسط بنده در کدها جایگذاری شده استاد */
                        /*با تشکر*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>

#define RESET "\033[0m"

#define BOLD "\033[1m"

#define BLACK_DISC "●"
#define WHITE_DISC "○"

#define BG_BLACK   "\033[40m"
#define BG_RED     "\033[41m"
#define BG_GREEN   "\033[42m"
#define BG_YELLOW  "\033[43m"
#define BG_BLUE    "\033[44m"
#define BG_PURPLE  "\033[45m"
#define BG_CYAN    "\033[46m"
#define BG_WHITE   "\033[47m"
#define BG_GRAY    "\033[100m"

#define BG_BBLACK  "\033[100m"
#define BG_BRED    "\033[101m"
#define BG_BGREEN  "\033[102m"
#define BG_BYELLOW "\033[103m"
#define BG_BBLUE   "\033[104m"
#define BG_BPURPLE "\033[105m"
#define BG_BCYAN   "\033[106m"
#define BG_BWHITE  "\033[107m"

#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define PURPLE  "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define GRAY    "\033[90m"
#define ORANGE  "\033[38;5;208m"

#define BBLACK  "\033[90m"
#define BRED    "\033[91m"
#define BGREEN  "\033[92m"
#define BYELLOW "\033[93m"
#define BBLUE   "\033[94m"
#define BPURPLE "\033[95m"
#define BCYAN   "\033[96m"
#define BWHITE  "\033[97m"

/*================================================================================================*/
/*================================================================================================*/
/*================================================================================================*/

char table[9][9];
char player_1[100], player_2[100];
int o_s = 0, x_s = 0, yellow_dots;
int board_choice;
int bot_level;
int ejra;

void help();
void simple_board(char turn_piece);
void colorful_board(char turn_piece);
void clear_input();
void print_bold_upper(const char *s);
void score(int *o_s, int *x_s);
void print_score();
int bot(char me);
int hard_bot(char me);
int in_bounds(int r, int c);
int player_move(int r, int c, char me);
int able_move(int r, int c, char me);
int return_piece(int r, int c, char me, int dr, int dc);
int bot_move(char me, int moves[][2]);
int count_bot(int r, int c, char me, int dr, int dc);
int count_flips(int r,int c,char me);


/*================================================================================================*/
/*================================================================================================*/
/*================================================================================================*/



int main() {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand((unsigned)time(NULL));

    int x, y;

    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            table[i][j] = '.';

    table[0][0] = ' ';
    for (int i = 1; i < 9; i++)
    {
        table[i][0] = '0' + i;
        table[0][i] = '0' + i;
    }

    table[4][4] = 'x'; table[5][5] = 'x';
    table[4][5] = 'o'; table[5][4] = 'o';

    while (1)
    {
        printf(CYAN "\n1 . Play pVp\n2 . Play pVb\n3 . How to play\n4 . EXIT\n" RESET);
        if (scanf("%d", &ejra) != 1)
        {
            system("cls||clear");
            printf(YELLOW "Invalid input! Enter a number.\n" RESET);
            clear_input();
            continue;
        }
        if (ejra == 1)
        {
            printf(CYAN "\n1 . Simple board\n2 . Colorful board\n" RESET);
            while (1)
            {
                if (scanf("%d", &board_choice) != 1)
                {
                    printf(YELLOW "Invalid input! Enter a number.\n" RESET);
                    clear_input();
                    continue;
                }
                if (board_choice == 1 || board_choice == 2) break;
                else printf(YELLOW "Please enter a right number!\n" RESET);
            }
            system("cls||clear");
            break;
        }
        else if (ejra == 2)
        {
            printf(CYAN "\n1 . Simple board\n2 . Colorful board\n" RESET);
            while (1)
            {
                if (scanf("%d", &board_choice) != 1)
                {
                    printf(YELLOW "Invalid input! Enter a number.\n" RESET);
                    clear_input();
                    continue;
                }
                if (board_choice == 1 || board_choice == 2) break;
                else printf(YELLOW "Please enter a right number!\n" RESET);
            }
            printf(CYAN "\nChoose the difficulty level of the robot.\n\n1 . Easy bot\n2 . Hard bot\n" RESET);
            while (1)
            {
                if (scanf("%d", &bot_level) != 1)
                {
                    printf(YELLOW "Invalid input! Enter a number.\n" RESET);
                    clear_input();
                    continue;
                }
                if (bot_level == 1 || bot_level == 2) break;
                else printf(YELLOW "Please enter a right number!\n" RESET);
            }
            system("cls||clear");
            break;
        }
        else if (ejra == 3) {system("cls||clear"), help();}
        else if ((ejra == 4) || (ejra == 0)) return 0;
        else {system("cls||clear"), printf(YELLOW "Please enter a right number!\n" RESET);}
    }



/*================================================================================================*/
/*================================================================================================*/
/*================================================================================================*/




    printf(CYAN "\n*** You can exit the game by entering (0) ***\n\n" RESET);
    printf(CYAN "*** And You can see the game guide by entering (9) ***\n\n" RESET);

    printf(WHITE "Please enter the name of Player 1 : " RESET);
    scanf("%99s", player_1);
    if (strcmp(player_1, "0") == 0) return 0;
    if (strcmp(player_1, "9") == 0) {system("cls||clear"), help(), main(); return 0;}

    if (ejra == 2) {
        strcpy(player_2, "BOT");
    }
    else {
        printf(RED "\nPlease enter the name of Player 2 : " RESET);
        scanf("%99s", player_2);
        if (strcmp(player_2, "0") == 0) return 0;
        if (strcmp(player_2, "9") == 0) {system("cls||clear"), help(), main(); return 0;}
    }

    system("cls||clear");

    printf(CYAN "\n*** You can exit the game by entering (0) ***\n\n" RESET);
    printf(CYAN "*** And You can see the game guide by entering (9) ***\n\n" RESET);
    score(&o_s, &x_s);
    print_score();
    if (board_choice == 1) simple_board('o');
    else colorful_board('o');

    int i = 0;

    while (i < 60)
    {
        char piece = (i % 2 == 0) ? 'o' : 'x';
        char *player = (i % 2 == 0) ? player_1 : player_2;

        if (piece == 'o') printf(WHITE), print_bold_upper(player); /*printf(WHITE BOLD "%s," RESET, player);*/
        else printf(RED), print_bold_upper(player); /*printf(RED BOLD "%s," RESET, player);*/
        printf(CYAN "\nit's your turn\n" RESET);

        if ((piece == 'x') && (ejra == 2) && (bot_level == 1))
        {
            char bot_answer[10];
            bot_answer[0] = '\0';

            while (strcmp(bot_answer, "1") != 0)
            {
                printf("Enter (1) to continue...\n");
                if (scanf("%9s", bot_answer) != 1)
                {
                    printf(YELLOW "Invalid input! Enter (1) to continue.\n" RESET);
                    clear_input();
                    continue;
                }
            }

            int turned_p = bot('x');
            if (turned_p == 0)
            {
                system("cls||clear");
                printf(YELLOW BOLD "\n=== No more moves available ===\n" RESET);
                printf(YELLOW BOLD "\n       === Game Over ===\n" RESET);
                break;
            }

            i++;
            system("cls||clear");

            printf(CYAN "\n*** You can exit the game by entering (0) ***\n\n" RESET);
            printf(CYAN "*** And You can see the game guide by entering (9) ***\n\n" RESET);

            score(&o_s, &x_s);
            print_score();

            if (board_choice == 1) simple_board('o');
            else colorful_board('o');

            printf(RED "# ");
            print_bold_upper(player);
            printf(RED " Flipped %d pieces! #\n\n" RESET, turned_p);

            bot_answer[0] = '\0';
        }

        else if ((piece == 'x') && (ejra == 2) && (bot_level == 2))
        {
            char bot_answer[10];
            bot_answer[0] = '\0';

            while (strcmp(bot_answer, "1") != 0)
            {
                printf("Enter (1) to continue...\n");
                if (scanf("%9s", bot_answer) != 1)
                {
                    printf(YELLOW "Invalid input! Enter (1) to continue.\n" RESET);
                    clear_input();
                    continue;
                }
            }

            int turned_p = hard_bot('x');
            if (turned_p == 0)
            {
                system("cls||clear");
                printf(YELLOW BOLD "\n=== No more moves available ===\n" RESET);
                printf(YELLOW BOLD "\n       === Game Over ===\n" RESET);
                break;
            }

            i++;
            system("cls||clear");

            printf(CYAN "\n*** You can exit the game by entering (0) ***\n\n" RESET);
            printf(CYAN "*** And You can see the game guide by entering (9) ***\n\n" RESET);

            score(&o_s, &x_s);
            print_score();

            if (board_choice == 1) simple_board('o');
            else colorful_board('o');

            printf(RED "# ");
            print_bold_upper(player);
            printf(RED " Flipped %d pieces! #\n\n" RESET, turned_p);

            bot_answer[0] = '\0';
        }

        else
        {
            printf("Row : ");
            if (scanf("%d", &x) != 1)
            {
                printf(YELLOW "Invalid row !\n" RESET);
                clear_input();
                continue;
            }
            if (x == 0) return 0;
            if (x == 9) {system("cls||clear"), help(), main(); return 0;}

            printf("Column : ");
            if (scanf("%d", &y) != 1)
            {
                printf(YELLOW "Invalid column !\n" RESET);
                clear_input();
                continue;
            }
            if (y == 0) return 0;
            if (x == 9) {system("cls||clear"), help(), main(); return 0;}

            if (x < 1 || x > 8 || y < 1 || y > 8)
            {
                printf(ORANGE "Coordinates must be between 1 and 8 !!!\n" RESET);
                continue;
            }
            if (table[x][y] != '.')
            {
                printf(ORANGE "This cell is not empty !!!\n" RESET);
                continue;
            }
            if (able_move(x, y, piece) == 0)
            {
                printf(YELLOW "Invalid move! please place your piece in a valid position.\n" RESET);
                continue;
            }
            int turned_p = player_move(x, y, piece);

            i++;
            system("cls||clear");

            printf(CYAN "\n*** You can exit the game by entering (0) ***\n\n" RESET);
            printf(CYAN "*** And You can see the game guide by entering (9) ***\n\n" RESET);

            score(&o_s, &x_s);
            print_score();
            char next_piece = (i % 2 == 0) ? 'o' : 'x';
            if (board_choice == 1) simple_board(next_piece);
            else colorful_board(next_piece);
            if(i % 2 == 1)
            {
                printf(WHITE "# ");
                print_bold_upper(player);
                printf(WHITE " Flipped %d pieces! #\n\n", turned_p); printf(RESET);
            }
            else
            {
                printf(RED "# ");
                print_bold_upper(player);
                printf(RED " Flipped %d pieces! #\n\n", turned_p); printf(RESET);
            }
        }
        if (!yellow_dots)
            {
                printf(YELLOW BOLD "\n=== No more moves available ===\n" RESET);
                printf(YELLOW BOLD "\n       === Game Over ===\n" RESET);
                break;
            }
        if (i == 60) printf(YELLOW BOLD "\n=== Game Over ===\n" RESET);
    }

    char *player_win = (o_s > x_s) ? player_1 : (x_s > o_s) ? player_2 : NULL;

    if (x_s == o_s)
    {
        printf(YELLOW BOLD "\n   === It's a tie ! ===\n" RESET);
    }
    else
    {
        printf(GREEN BOLD "\n   === %s you won ! ===\n" RESET, player_win);
    }
    
    return 0;
}




/*================================================================================================*/
/*================================================================================================*/
/*================================================================================================*/






// check move in the board

int in_bounds(int r, int c) {
    return (r >= 1 && r <= 8 && c >= 1 && c <= 8);
}

// make a move

int player_move(int r, int c, char me) {
    if (!in_bounds(r, c)) return 0;
    if (table[r][c] != '.') return 0;

    int dr[8] = {-1,-1,-1, 0, 0, 1, 1, 1};
    int dc[8] = {-1, 0, 1,-1, 1,-1, 0, 1};
    
    int flipped = 0;
    for (int k = 0; k < 8; k++)
        flipped += return_piece(r, c, me, dr[k], dc[k]);

    if (flipped == 0) return 0;
    table[r][c] = me;
    return flipped;
}

// check the right move

int able_move(int r, int c, char me) {
    if (!in_bounds(r, c)) return 0;
    if (table[r][c] != '.') return 0;

    char opp = (me == 'o') ? 'x' : 'o';

    int dr[8] = {-1,-1,-1, 0, 0, 1, 1, 1};
    int dc[8] = {-1, 0, 1,-1, 1,-1, 0, 1};

    for (int k = 0; k < 8; k++)
    {
        int i = r + dr[k];
        int j = c + dc[k];
        int seen_opp = 0;

        while (in_bounds(i, j) && table[i][j] == opp)
        {
            seen_opp = 1;
            i += dr[k];
            j += dc[k];
        }

        if (seen_opp && in_bounds(i, j) && table[i][j] == me) return 1;
    }
    return 0;
}

// return and flip pieces

int return_piece(int r, int c, char me, int dr, int dc) {
    char opp = (me == 'o') ? 'x' : 'o';

    int i = r + dr, j = c + dc;
    int count = 0;
    
    while (in_bounds(i, j) && table[i][j] == opp) 
    {
        count++;
        i += dr;
        j += dc;
    }

    if (count == 0) return 0;
    if (!in_bounds(i, j)) return 0;
    if (table[i][j] != me) return 0;

    i = r + dr;
    j = c + dc;
    for (int k = 0; k < count; k++) {
        table[i][j] = me;
        i += dr;
        j += dc;
    }
    return count;
}

int bot_move(char me, int moves[][2]) {
    int num = 0;
    for (int r = 1; r <= 8; r++)
    {
        for (int c = 1; c <= 8; c++)
        {
            if (able_move(r, c, me))
            {
                moves[num][0] = r;
                moves[num][1] = c;
                num++;
            }
        }
    }
    return num;
}

int count_bot(int r, int c, char me, int dr, int dc) {
    char opp = (me=='o') ? 'x' : 'o';
    int i = r + dr, j = c + dc, cont = 0;

    while (in_bounds(i,j) && table[i][j] == opp) 
    { 
        cont++; 
        i += dr; 
        j += dc; 
    }

    if (cont == 0 ) return 0;

    if (!in_bounds(i,j)) return 0;

    if (table[i][j] != me) return 0;

    return cont;
}

int count_flips(int r,int c,char me) {
    int dr[8] = {-1,-1,-1, 0, 0, 1, 1, 1};
    int dc[8] = {-1, 0, 1,-1, 1,-1, 0, 1};

    int total = 0;
    for(int k = 0; k < 8; k++) total += count_bot(r, c, me, dr[k], dc[k]);
    return total;
}


// bot player

int bot(char me) {
    int moves[64][2];
    int n = bot_move(me, moves);
    if (n == 0) return 0;
    int idx = rand() % n;
    int r = moves[idx][0], c = moves[idx][1];
    return player_move(r, c, me);
}

// hard bot player

int hard_bot(char me) {
    int best_r = -1, best_c = -1, best = -1;

    for (int r = 1; r <= 8; r++)
    {   
        for (int c = 1; c <= 8; c++)
        {
            if (able_move(r, c, me))
            {
                int flips = count_flips(r, c, me);
                if (flips > best)
                {
                    best = flips;
                    best_r = r; best_c = c;
                }
            }
        }
    }

    if (best_r == -1) return 0;
    return player_move(best_r, best_c, me);
}




/*================================================================================================*/
/*================================================================================================*/
/*================================================================================================*/





// bourd with color and score

void colorful_board(char turn_piece) {
    yellow_dots = 0;
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            if (i == 0 || j == 0)
            {
                printf(" %c ", table[i][j]);
                continue;
            }

            const char *background = ((i + j) % 2 == 0) ? BG_BLACK: BG_GRAY; // اینو یاد گرفتم که کانست برای اینه که در طول ریست شدن متغیر که همون بکگراند هست عوض نشه

            if (table[i][j] == 'o'){
                printf(BOLD WHITE "%s ● %s", background, RESET);
            }
            else if (table[i][j] == 'x'){
                printf(BOLD RED "%s ● %s", background, RESET);
            }
            else {
                if (able_move(i, j, turn_piece))
                {
                    printf(YELLOW "%s . %s", background, RESET);
                    yellow_dots = 1;
                }
                else
                    printf("%s   %s", background, RESET);
            }
        }
        printf("\n");
    }
    printf("\n");
}


// simple board

void simple_board(char turn_piece) {
    yellow_dots = 0;
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++) 
        {
            if (i == 0 || j == 0)
            {
                printf(" %c ", table[i][j]);
                continue;
            }

            if (table[i][j] == 'o')
                printf(WHITE " ● " RESET);
            else if (table[i][j] == 'x')
                printf(RED " ● " RESET);
            else {
                if (able_move(i, j, turn_piece))
                {
                    printf(YELLOW " . " RESET);
                    yellow_dots = 1;
                }
                else
                    printf(" %c ", table[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}





/*================================================================================================*/
/*================================================================================================*/
/*================================================================================================*/




// clean the invalide data

void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// guide

void help() {
    printf(YELLOW "\n=== OTHELLO GAME GUIDE ===\n\n" RESET);

    printf(GREEN "Goal:\n" );
    printf("Capture more pieces than your opponent.\n\n" RESET);

    printf(BLUE "How to play:\n");
    printf("- Enter row and column numbers between 1 and 8.\n");
    printf("- A valid move must surround one or more opponent pieces.\n");
    printf("- Surrounded pieces will flip to your color.\n");
    printf("- You are not allowed to place a piece in an invalid or unmarked position.\n\n" RESET);

    printf(PURPLE "End of the game:\n");
    printf("- The game ends when the board is full or no moves remain.\n");
    printf("- The player with more pieces wins.\n\n" RESET);

    printf(YELLOW "Enter 0 anytime to exit the game.\n\n" RESET);
}

// up and bold characters

void print_bold_upper(const char *s) {
    printf(BOLD);
    while (*s)
    {
        putchar(toupper(*s)); // به جان استاد میدونم این چجوری کار میکنه 
        s++;
    }
    printf(RESET);
}

// comput score

void score(int *o_s, int *x_s) {
    *o_s = 0; *x_s = 0;
    for (int i = 1; i <= 8; i++)
        for (int j = 1; j <= 8; j++)
            if (table[i][j] == 'o') (*o_s)++;
            else if (table[i][j] == 'x') (*x_s)++;
}

// print score

void print_score() {
    int o, x;
    score(&o, &x);
    printf(WHITE BOLD"\n   ( %d ) ", o);
    print_bold_upper(player_1);
    printf(GREEN " VS " RESET);
    printf(RED);
    print_bold_upper(player_2);
    printf(RED BOLD " ( %d )\n" RESET, x);
    printf("\n");
}



/*================================================================================================*/
/*================================================================================================*/
/*================================================================================================*/
