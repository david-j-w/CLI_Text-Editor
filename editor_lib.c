#include "editor_lib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ll_text *add_node(char *text){
	ll_text *out;
	out = (ll_text*)calloc(1, sizeof(ll_text));
	out->text = strdup(text);

	return out;
}
// Functions about ll_text...
// append a line: add to the end of the linked list
ll_text *append_text(ll_text *list, char *text) {
  ll_text *out;
  ll_text *prev = list;
	
  out = add_node(text);
  
  if(!list){
    return out;

  }

  while(prev->next != NULL){
	  
	  prev = prev->next; //on the prev node?
	}

  prev->next = out;


  return list;
}

void save_to_file(ll_text *list, const char *filename) {
  FILE *outfile = fopen(filename, "w");
  for (ll_text *here = list; here; here = here->next) {
    fprintf(outfile, "%s\n", here->text);
  }
  fclose(outfile);
}

int ll_text_length(ll_text *list) {
	int count = 0;
	ll_text *scanner = list;

	if(list == NULL){
		return 0;
	}
	
	while(scanner){
		scanner = scanner->next;
		count++;
	}


  return count;
}

// insert a specific line: add to specific place in the linked list; this is the
// new entry at the specified line

ll_text *insert_text(ll_text *list, char *text, int position) {
  	ll_text *new;
	ll_text *current = list;
	int end = ll_text_length(list) - 2;//end is 2 away for currentto point to correct position
	
	if(position == end){
		new = append_text(list, text);
		return new;
	}

	new = add_node(text);

	if(position == 0 && list != NULL){
		new->next = list;
		return new;
	}
	

	for(int i = 0; i < position - 1; i++){
		if(current->next == NULL){
		  printf("You cannot insert there! Please choose a different line");
			return list;
		}
	
		current = current->next;
	}
	//current node pointed at will point at new
	new->next = current->next; 
	current->next = new;
	
	return list;
}

// delete a specific line: delete the ith entry in the linked list and return
// the new front of the linked list.
ll_text *delete_text(ll_text *list, int position) {
  	ll_text *out;	
	ll_text *delete_me;
	ll_text *current = list;
	int end = ll_text_length(list) - 2;

	if(list == NULL){
		return NULL;
	}

	if(position == 0){
		out = list->next;
		free(list->text);
		free(list);

		return out;
	} else if(position > end){
		printf("Boy that was easy, that line already isn't there!");
		return list;
	}
	

	for(int i = 0; i < position - 1; i++){
		current = current->next;
	}
	delete_me = current->next;
	current->next = current->next->next;
        free(delete_me->text);
	free(delete_me);       
	
	return list; 
}

// replace a line: go to the specific entry, free the text that's there, replace
// it with a copy of the specified text.
ll_text *replace_text(ll_text *list, char *text, int position) {

  	ll_text *current = list;

	for(int i = 0; i < position; i++){
		current = current->next;	
	}

	free(current->text);

	current->text = strdup(text);

	return list;
}

// duplicate a list. Returns a copy of the list, including newly copied versions
// of all of the strings.


ll_text *duplicate_ll_text(ll_text *list) {
  	
	ll_text *copy = NULL;


	ll_text *current = list;

	if(!current){
		return current;
	}

	while(current->next != NULL){
		copy = append_text(copy, current->text); 
		current = current->next;
		
	
	}
	copy = append_text(copy, current->text);
	
	
	return copy;
}

// functions about the state stack...
ll_text_stack *load_from_file(const char *filename) {
  ll_text *lines = NULL;
  ll_text_stack *stack = calloc(1, sizeof(ll_text_stack));
  char buf[1024];
  FILE *infile = fopen(filename, "r");
  while (fgets(buf, 1024, infile)) {
    chomp(buf);
    lines = append_text(lines, buf);
  }
  stack->lines = lines;
  fclose(infile);
  return stack;
}

ll_text_stack *new_stack_empty_text(void) {
  ll_text_stack *stack = calloc(1, sizeof(ll_text_stack));

  return stack;
}

// Push a new state onto the stack that's an exact copy of the state currently
// at the top.
ll_text_stack *push_duplicate(ll_text_stack *stack) {
  	
	ll_text_stack *out;

	out = calloc(1, sizeof(ll_text_stack));
	out->lines = duplicate_ll_text(stack->lines);
	out->next = stack;
	return out;
}

// Push a new entry onto the stack that has an empty ll_text at the top.
ll_text_stack *push_empty(ll_text_stack *stack) {
  	
	ll_text_stack *out;
	out = calloc(1, sizeof(ll_text_stack));
	out->next = stack;
	out->lines = NULL;


	return out;
}

void free_ll(ll_text *list){
	if(list != NULL){
		free_ll(list->next);
		free(list->text);
		free(list);
	}
}
// undo, removing the most recent state
// this has to free all the memory associated with that state
ll_text_stack *pop_stack(ll_text_stack *stack) {
	ll_text_stack *out;

	out = stack->next;

	free_ll(stack->lines);
	free(stack);

  	return out;
}

// Find the first newline in the input and replace it with \0
void chomp(char *s) {
  for (int i = 0; s[i]; i++) {
    if (s[i] == '\n' || s[i] == '\r') {
      // Check for \r in case we're on Windows or a very old Mac??
      // Look, I won't stop you from doing CSE 13s on a Mac from 2001 or prior.
      s[i] = '\0';
      break;
    }
  }
}
