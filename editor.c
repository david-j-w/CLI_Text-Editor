#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "editor_lib.h"

#define ANSI_RED "\x1b[31m"
#define ANSI_GREEN "\x1b[32m"
#define ANSI_YELLOW "\x1b[33m"
#define ANSI_BLUE "\x1b[34m"
#define ANSI_MAGENTA "\x1b[35m"
#define ANSI_CYAN "\x1b[36m"
#define ANSI_RESET "\x1b[0m"

//char *highlight_syntax(char *s){
		
//}
void print_help(void) {
  printf("valid commands are...\n");
  printf("- %shelp:%s display this message\n", ANSI_GREEN, ANSI_RESET);
  printf("- %slist:%s display current text in memory with line numbers\n", ANSI_GREEN, ANSI_RESET);
  printf("- %sundo:%s revert to the previous state (undoing can be undone)\n", ANSI_GREEN, ANSI_RESET);
  printf("- %sredo:%s undoes undo (new)\n", ANSI_GREEN, ANSI_RESET);
  printf("- %sappend:%s add a new line to the end of the text\n", ANSI_GREEN, ANSI_RESET);
  printf("- %scopy:%s copies the first specified line of text to another line (new) \n", ANSI_GREEN, ANSI_RESET);
  printf("- %sinsert:%s add a new line to the text at an existing line number\n", ANSI_GREEN, ANSI_RESET);
  printf("- %sreplace:%s change the text at an existing line number\n", ANSI_GREEN, ANSI_RESET);
  printf("- %sadd:%s adds text to end of specified line (new)\n", ANSI_GREEN, ANSI_RESET);
  printf("- %sdelete:%s remove an existing line\n", ANSI_GREEN, ANSI_RESET);
  printf("- %sclear:%s make the buffer be empty (this can be undone)\n", ANSI_GREEN, ANSI_RESET);
  printf("- %ssave:%s write the file to disk\n", ANSI_GREEN, ANSI_RESET);
  printf("- %squit:%s exit the program\n", ANSI_GREEN, ANSI_RESET);
  printf("- %sreverse:%s reverses the text on a line (new)\n", ANSI_GREEN, ANSI_RESET);
}

// Prompt the user for a line number; keep asking until we get a useful answer.
int prompt_for_line_number(char *msg, int length) {
  bool good_number = false;
  int linenum;
  char buf[1024];
  while (!good_number) {
    printf("%s\n", msg);
    fgets(buf, 1024, stdin);
    chomp(buf);
    linenum = strtol(buf, NULL, 10) - 1;
    if (linenum >= 0 && linenum < length) {
      good_number = true;
    } else {
      printf("invalid line number.\n");
    }
  }
  return linenum;
}
//TODO: 
//function to do syntax highlighting on a string (may need to write a diff display?)
//search
//copy line - done
//add to end of line - done
//reverse line - done
//all upper or lowercase
//customize colors for command, help menu and file name - done
//redo - done
ll_text_stack *push_duplicate_redo(ll_text_stack *stack, ll_text_stack*redo) {

        ll_text_stack *out;

        out = calloc(1, sizeof(ll_text_stack));
        out->lines = duplicate_ll_text(stack->lines);
        out->next = redo;
        return out;
}

int main(int argc, char *argv[]) {


  if (argc != 2) {
    fprintf(stderr, "USAGE: editor <filename>\n");
    return 0;
  }
  const char *filename = argv[1];

  printf("%s**************************************\n", ANSI_MAGENTA);
  printf("* welcome to the cse13s text editor! *\n");
  printf("**************************************%s\n", ANSI_RESET);
  printf("editing %s%s%s\n", ANSI_CYAN,filename, ANSI_RESET);

  const int BUFSIZE = 1024;
  char buf[BUFSIZE];
  char *result;

  ll_text_stack *stack = NULL;
  ll_text_stack *r_stack = NULL;

  if (access(filename, F_OK) == 0) {
    stack = load_from_file(filename);
    printf("loaded %s%s%s from disk\n",ANSI_CYAN, filename,ANSI_RESET);
  } else {
    stack = new_stack_empty_text();
  }
  while (true) {
    printf("%scommand: %s", ANSI_GREEN, ANSI_RESET);
    result = fgets(buf, BUFSIZE, stdin);
    if (!result) {
      break;
    }
    chomp(result);

    if (!strcmp(buf, "quit") || !strcmp(buf, "q")) {
      break;
    } else if (!strcmp(buf, "help") || !strcmp(buf, "?")) {
      print_help();
    } else if (!strcmp(buf, "list")) {
			
      ll_text *here = stack->lines;

      for (int i = 1; here; i++) {
        printf("%4d|%s\n", i, here->text);
        here = here->next;
      }


    } else if (!strcmp(buf, "save")) {
      save_to_file(stack->lines, filename);
      printf("saved to %s\n", filename);
    } else if (!strcmp(buf, "append")) {
      printf("type the new line to add to the file.\n");
      result = fgets(buf, BUFSIZE, stdin);
      chomp(buf);

      // make a new stack entry so we can undo
      stack = push_duplicate(stack);
      stack->lines = append_text(stack->lines, buf);
    } else if (!strcmp(buf, "insert")) {
      int length = ll_text_length(stack->lines);
      if (!length) {
        printf("can't insert; there are currently no lines. "
               "use append instead.\n");
        continue;
      }
      int linenum = prompt_for_line_number(
          "at which line number (1-indexed) would you like to insert?", length);
      printf("type the new line to add to the file at that line number.\n");
      result = fgets(buf, BUFSIZE, stdin);
      chomp(buf);

      // make a new stack entry so we can undo
      stack = push_duplicate(stack);
      stack->lines = insert_text(stack->lines, buf, linenum);
    } else if (!strcmp(buf, "replace")) {
      int length = ll_text_length(stack->lines);
      if (!length) {
        printf("can't replace; there are currently no lines.\n");
        continue;
      }
      int linenum = prompt_for_line_number(
          "which line number (1-indexed) would you like to replace?", length);
      printf("type the new line to put at that line number.\n");
      result = fgets(buf, BUFSIZE, stdin);
      chomp(buf);

      // make a new stack entry so we can undo
      stack = push_duplicate(stack);
      stack->lines = replace_text(stack->lines, buf, linenum);
    } else if (!strcmp(buf, "delete")) {
      int length = ll_text_length(stack->lines);
      if (!length) {
        printf("can't delete; there are currently no lines.\n");
        continue;
      }
      int linenum = prompt_for_line_number(
          "which line number (1-indexed) would you like to delete?", length);

      // make a new stack entry so we can undo
      stack = push_duplicate(stack);
      stack->lines = delete_text(stack->lines, linenum);
    } else if (!strcmp(buf, "clear")) {
      // push an empty ll_text onto the stack
      stack = push_empty(stack);
    } else if (!strcmp(buf, "undo")) {
      // pop from the stack
      ll_text_stack *tmp;
      tmp = r_stack;

      r_stack = push_duplicate(stack);
      r_stack->next = tmp;

      stack = pop_stack(stack);

      if (!stack) {
        stack = new_stack_empty_text();
      }
      //************************
      //*start of new additions*
      //************************

	} else if(!strcmp(buf, "redo")){

		if(!r_stack){
			printf("Nothing to redo!\n");
			continue;
		}

		ll_text_stack *tmp;
		tmp = stack;
		stack = push_duplicate(r_stack);
		r_stack = pop_stack(r_stack);
		stack->next = tmp;
		
	
  } else if(!strcmp(buf, "reverse")){

      int length = ll_text_length(stack->lines);

      int linenum = prompt_for_line_number(
          "which line number (1-indexed) would you like to reverse?", length);
	ll_text *current = stack->lines;

	for(int i = 0; i < linenum; i++){ 
		current = current->next;
	}
	
      char new[1024] = {'\0'};

      int j = strlen(current->text) - 1;

      for(int i = 0; i < (int)strlen(current->text); i++){
	  new[i] = current->text[j - i];
      }

       stack = push_duplicate(stack);
       stack->lines = replace_text(stack->lines, new, linenum);

    } else if(!strcmp(buf, "copy")){
	
      int length = ll_text_length(stack->lines);
      
      if(!length){
	printf("There is nothing to copy!\n");
	continue;
      }
      
      int linenum_c = prompt_for_line_number(
          "which line number (1-indexed) would you like to copy?", length);
	
      int linenum_p = prompt_for_line_number(
          "which line number (1-indexed) would you like to copy to?", length);

	ll_text *current = stack->lines;

	for(int i = 0; i < linenum_c; i++){ 
		current = current->next;
	}
	// make a new stack entry for undo	
       stack = push_duplicate(stack);
       stack->lines = insert_text(stack->lines, current->text, linenum_p);
}else if(!strcmp(buf, "add")){

	int length = ll_text_length(stack->lines);

      if(!length){
	printf("There is nothing to add to!\n");
	continue;
      }
	
      int linenum = prompt_for_line_number(
	   "which line number (1-indexed) would you like to add text to?", length);
      ll_text *current = stack->lines;

      for(int i = 0; i < linenum; i++){
	current = current->next;
      }

      printf("type the new line to put at that line number.\n");
      result = fgets(buf, BUFSIZE, stdin);
      chomp(buf);

      char new[1024] = {'\0'};

      strcat(new, current->text);
      strcat(new, buf);

	// make a new stack entry for undo	
       stack = push_duplicate(stack);
       stack->lines = replace_text(stack->lines, new, linenum);


  }else {
      printf("unknown command: %s\n", buf);
    }
  }
  // done with the loop. Clean up by undoing until the stack is empty.
  while (stack) {
    stack = pop_stack(stack);
  }
  while (r_stack) {
    r_stack = pop_stack(r_stack);
  }
  
  printf("bye!\n");
  return 0;
}
