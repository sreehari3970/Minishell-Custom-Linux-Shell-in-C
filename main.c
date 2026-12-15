#include "minishell.h"

char prompt[25]="minishell$: ";
char input_str[25];
char current_state[100]="minishell$: ";
int main(){
    system("clear");
    scan_input();
    return 0;
}