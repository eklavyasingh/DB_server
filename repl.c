#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <stdint.h>


#define COLUMN_USER_NAME as 32;
#define COLUMN_EMAIL_SIZE as 255;

//Structure of a buffer
typedef struct{
	char* text_buffer;
	size_t capacity;
	ssize_t actual_input_length;
} InputBuffer;

//Making new buffers
InputBuffer* create_buffer(){
	InputBuffer* new_buffer=(InputBuffer*)malloc(sizeof(InputBuffer));

	new_buffer->text_buffer=NULL;
	new_buffer->capacity=0;
	new_buffer->actual_input_length=0;

	return new_buffer;
}

//Clear buffer
void close_buffer(InputBuffer* new_buffer){
	free(new_buffer->text_buffer);
	free(new_buffer);
}

//Read input
void read_input(InputBuffer* new_buffer){
	ssize_t bytes_read=getline(&(new_buffer->text_buffer),&(new_buffer->capacity),stdin);
	if (bytes_read<=0){
		printf("Invalid Input");
		exit(0);
	}
	new_buffer->capacity=bytes_read-1;
	new_buffer->text_buffer[bytes_read-1]=0;
	return;
}

void print_prompt(){printf("db > ");}

//Defining commands to be sorted, enumerations
typedef enum{
	META_COMMAND_SUCCESS,
	META_COMMAND_UNRECOGNISED_COMMAND
} MetaCommandResult;

typedef enum{
	STATEMENT_INSERT,
	STATEMENT_SELECT
} StatementType;

typedef enum{
	PREPARE_SUCESS,
	PREPARE_UNRECOGNISED_COMMAND
} PrepareResult;

typedef enum{
	EXECUTE_SUCCESS,
	EXECUTE_FAILIURE
} ExecuteStatus;


typedef struct{
	uint32_t id;
	char username[32];
	char email[255];
} Row;


//Meta command function
MetaCommandResult do_meta_command(InputBuffer* new_buffer){
	if (strcmp(new_buffer->text_buffer,".exit")==0){
		return META_COMMAND_SUCCESS;
	}
	else {return META_COMMAND_UNRECOGNISED_COMMAND;}
}

typedef struct{
	StatementType statement_command;
} Statement;

PrepareResult prepare_statement (InputBuffer* new_buffer, Statement* todo_statement) {
	if (strncmp(new_buffer->text_buffer, "select",6)==0){
		todo_statement->statement_command=STATEMENT_SELECT;
		return PREPARE_SUCESS;
	} else if (strncmp(new_buffer->text_buffer, "insert",6)==0){
		todo_statement->statement_command=STATEMENT_INSERT;
		return PREPARE_SUCESS;
	} else {return PREPARE_UNRECOGNISED_COMMAND;};
}

void serialize_row(Row* source, void* destination){
	memcopy(source, destination, bytes)
}

void deserialize_row(void* source, Row* destination){
	memcopy(source, destination, bytes)
}

ExecuteStatus execute_statement(Statement* todo_statement){
	switch (todo_statement->statement_command){
	case STATEMENT_INSERT:
		printf("Insert function is a work in progress\n");
		return EXECUTE_SUCCESS;
		break;
	case STATEMENT_SELECT:
		printf("Select function is a work in progress\n");
		return EXECUTE_SUCCESS;
		break;
	default:
		return EXECUTE_FAILIURE;
	}
}


//Main funtion
int main(){

	InputBuffer* typed_buffer=create_buffer();
	Statement main_statement;
	while (1){

		print_prompt();
		read_input(typed_buffer);

		if (typed_buffer->text_buffer[0]=='.'){
			MetaCommandResult Meta_result=do_meta_command(typed_buffer);
			switch(Meta_result){
			case META_COMMAND_SUCCESS:
				close_buffer(typed_buffer);
				exit(0);
				break;
			case META_COMMAND_UNRECOGNISED_COMMAND:
				printf("Command %s not found\n", typed_buffer->text_buffer);
				continue;
			}
		};

		PrepareResult what_todo = prepare_statement(typed_buffer, &main_statement);
		switch(what_todo){
		case PREPARE_SUCESS:
			printf("executing...\n");
			ExecuteStatus execute_result=execute_statement(&main_statement);
			if (execute_result==EXECUTE_SUCCESS){
				printf("Command Executed\n");
			} else{
				printf("Execution Failiure\n");
			}
			break;
		case PREPARE_UNRECOGNISED_COMMAND:
			printf("Unrecognised Command :(\n");
		}


	}
	return 0;
}