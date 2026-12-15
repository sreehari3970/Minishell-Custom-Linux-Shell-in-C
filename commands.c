#include "minishell.h"

char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help","fg","bg","jobs", NULL};

extern char *external_commands[155];
extern int child_status;
struct list *head=NULL;
struct list *last;
int bg_pid;

char *get_command(char *input_str){
	char *input=malloc(20);
	if(input==NULL){
		perror("Error");
		exit(-1);
	}
	int i=0;
	while(input_str[i]!=' ' && input_str[i]!='\0'){
		input[i]=input_str[i];
		i++;
	}
	input[i]='\0';
	return input;
}

void extract_external_commands(char **external_commands){
	int fd=open("external_cmd.txt",O_RDONLY);
	if(fd==-1){
		perror("Error:");
		exit(-1);
	}
	char ch;
	int i=0;

	char str[30];
	int ind=0;

	while((read(fd,&ch,1))>0){
		
		if(ch=='\r')                         
			continue;

		if(ch!='\n'){
			str[ind]=ch;
			ind++;
		}
		else{
			str[ind]='\0';
			external_commands[i]=calloc(ind+1,1);
			if(external_commands[i]==NULL){
				perror("Error");
				exit(-1);
			}
			strcpy(external_commands[i],str);
			ind=0;
			i++;
		}
	}

	close(fd);

	if(ind>0){
	str[ind]='\0';
	external_commands[i]=calloc(ind+1,1);
	if(external_commands[i]==NULL){
			perror("Error");
			exit(-1);
	}
	strcpy(external_commands[i],str);
	i++;
	}

	external_commands[i]=NULL;
}

int check_command_type(char *command){

	int i=0;
	
	while(builtins[i]!=NULL){
		if(strcmp(builtins[i],command)==0)
			return BUILTIN;
		i++;
	}

	i=0;
	while(external_commands[i]!=NULL){
		if(strcmp(external_commands[i],command)==0)
			return EXTERNAL;
		i++;
	}
	return NO_COMMAND;
}

void execute_internal_commands(char *input_str){
	if(strncmp(input_str,"cd",2)==0){
		chdir(input_str+3);
	}
	else if(strcmp(input_str,"pwd")==0){
		//implement pwd
		char buff[200];
		getcwd(buff,200);
		puts(buff);
	}
	else if(strcmp(input_str,"exit")==0){
		exit(0);
	}
	else if(strcmp(input_str,"echo $$")==0){
		printf("%d\n",getpid());
	}
	else if(strcmp(input_str,"echo $?")==0){
		printf("%d\n",child_status);
	}
	else if(strcmp(input_str,"echo $SHELL")==0){
		printf("%s\n",getenv("SHELL"));
	}
	else if(strcmp(input_str,"jobs")==0){
		print_list(head);
	}
	else if(strcmp(input_str,"fg")==0){
		last=get_last(head);
		if(last==NULL){
			puts("-bash: fg: current: no such job");
			return;
		}
		kill(last->pid,SIGCONT);
		waitpid(last->pid,&child_status,WUNTRACED);
		if(WIFEXITED(child_status)){
			delete_last(&head);
		}
	}

	else if(strcmp(input_str,"bg")==0){
		last=get_last(head);
		if(last==NULL){
			puts("-bash: bg: current: no such job");
			return;
		}
		kill(last->pid,SIGCONT);
		bg_pid=last->pid;
	}
	
	else{
		printf("Currently This Command is not Available\n");
	}
}

void execute_external_commands(char *input_str){
	int count=0;
	int i=0;
	while(input_str[i]==' '){
		i++;
	}
	while(input_str[i]!='\0'){
		if(input_str[i]==' ' && input_str[i-1]!=' ')
			count++;
		i++;
	}
	if(input_str[i]=='\0' && input_str[i-1]!=' ')
		count++;

	char *cmd[count+1];

	int pipe_flag=0;

	i=0;
	int arr_ind=0;
	int ind=0;
	while(input_str[i]!='\0'){
		while(input_str[i]==' ')
		{
			i++;
		}
		char str[25];
		while(input_str[i]!=' ' && input_str[i]!='\0'){
			str[ind]=input_str[i];
			ind++;
			i++;
		}
		str[ind]='\0';
		cmd[arr_ind]=calloc(ind+1,1);
		strcpy(cmd[arr_ind],str);
		ind=0;
		arr_ind++;
	}
	cmd[arr_ind]=NULL;
	for(int i=0;i<arr_ind;i++){
		if(strcmp(cmd[i],"|")==0)
			pipe_flag=1;
	}
	if(pipe_flag){
		int cmd_pos[count];
		cmd_pos[0]=0;
		int j=1;
		for(int i=1;i<count;i++){
			if(strcmp(cmd[i],"|")==0)
			{
				cmd[i]=NULL;
				cmd_pos[j++]=i+1;
			}
		}
		int cmd_count=j;
		for(int i=0;i<cmd_count;i++)
		{
			int fd[2];
			if(i+1!=cmd_count)
				pipe(fd);
			int pid;
			pid=fork();
			switch(pid){
				case -1:
					puts("Failure in Pipe Creation");
					exit(-1);
				case 0:
					
					if(i+1!=cmd_count){
						close(fd[0]);
						dup2(fd[1],STDOUT_FILENO);
						close(fd[1]);
					}
					execvp(cmd[cmd_pos[i]],cmd+cmd_pos[i]);
					exit(0);
				default:
					wait(NULL);
					if(i+1!=cmd_count){
					close(fd[1]);
					dup2(fd[0],STDIN_FILENO);
					close(fd[0]);
					}

			}
		}
	}
	else{
		execvp(cmd[0],cmd);
	}
}