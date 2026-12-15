#include "minishell.h"

extern char prompt[25];
extern char input_str[25];
extern struct list *head;
extern struct list *last;
extern int bg_pid;

char *external_commands[155];

int pid;
int child_status;

void signal_handler(int signum){
    
        if(signum==SIGINT){
            if(pid==0){
                if(strcmp(prompt,"minishell$: ")==0){
                    printf(ANSI_COLOR_GREEN"\n%s"ANSI_COLOR_RESET,prompt);
                }
                 else{
                    printf("\n%s",prompt);
                
            }
        fflush(stdout);}
        }
        else if(signum==SIGTSTP){
            if(pid==0){
                if(strcmp(prompt,"minishell$: ")==0)
                    printf(ANSI_COLOR_GREEN"\n%s"ANSI_COLOR_RESET,prompt);
                 else
                    printf("\n%s",prompt);
                fflush(stdout);
            }
            else{
                insert_last( &head , input_str);
            }
        }
        else if(signum==SIGCHLD){
            if(waitpid(bg_pid,NULL,WNOHANG)>0)
                delete_bg_process(&head, bg_pid);

}
}

void scan_input(){

    signal(SIGINT,signal_handler);
    signal(SIGTSTP,signal_handler);
    signal(SIGCHLD,signal_handler);

    extract_external_commands(external_commands);

    while(1){
    if(strcmp(prompt,"minishell$: ")==0)
        printf(ANSI_COLOR_GREEN"%s"ANSI_COLOR_RESET,prompt);
    else
        printf("%s",prompt);
    scanf("%[^\n]",input_str);
    getchar();
    if(strcmp(input_str,"")==0)
        continue;
    if(strncmp(input_str,"PS1=",4)==0){
        if(input_str[4]!=' ')
            strcpy(prompt,input_str+4);
        else
            printf("Error");
        continue;
    }
    char *first_cmd = get_command(input_str);
    int ret;
    ret = check_command_type(first_cmd);
    if(ret == BUILTIN){
        execute_internal_commands(input_str);
    }
    else if(ret == EXTERNAL){
        pid=fork();
        switch(pid){
            case -1:
                perror("");
                exit(-1);
            case 0:
                signal(SIGINT,SIG_DFL);
                signal(SIGTSTP,SIG_DFL);
                execute_external_commands(input_str);
                exit(0);
            default:
                waitpid(pid,&child_status,WUNTRACED);
                pid=0;
            }
    }
    else{
        printf("Command '%s' not found\n",first_cmd);
    }
    }
}
