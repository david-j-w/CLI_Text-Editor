## **Design doc for HW4**
### *Creating a text editor with added features!*

### `ll_text *append_text(ll_text *list, char *text):`
* check to see if list exists
  * if not 
    * allocate new memory for the `ll_text` struct and set it to the text with `strdup(list->text, text)`
    * return the new node
  * if list is not empty 
    * scan to end of list
    * keep an extra pointer pointed to node where `->next` is equal to `NULL` 
    * allocate memory for new node and set it with `strdup`
    * set the item before's 'next' pointer to the location of the newly added item
* return the head of the list *unchanged if doing an append*

### `ll_text *insert_text(ll_text *list, char *text, int position):`
* largely the same as append text except it will stop scanning until it is in position
  * create a new node
  * if list is empty just returns the memory address of the new node `(pointer to ll_text)` 
  * if inserting at end determined by checking `list->next == NULL` then just run append
  * if inserting between two lines `list->Next != NULL` and position is not 0
    * *(Possibly make an `add_to_front` helper function to use if position is 0 and pushing onto stack)*
    * keep track of last node and current node with two pointer variables
    * change current node to point to the previous nodes `->next`
    * change the previous nodes next to the current node
    * looks like: 
      * `previous->next (current is out in space)`
      * `current->next = previous->next`
      * `previous->next = current 
* returns head of list *likely unchanged*
 
### `ll_text *delete_text(ll_text *list, int position)`
* loops through to desired node
* keeps a pointer on node before node to be deleted
* sets node to delete's next to a temp variable
* frees the deleted node
* uses temp to point previous node in the right direction

### `ll_text *replace_text(ll_text *list, char *text, int position)`
* loop to desired node *(this would be another good helper function to write)*
* free desired nodes text
* `strdup` text into desired `node->text`
* return front of new list

### `ll_text *duplicate_ll_text(ll_text *list)`
* for loop using append to copy each node onto a new list using a new pointer
* returns the new pointer

### `int ll_text_length(ll_text *list)`
* if `list == NULL` return 0
* loop through list and return the count of items when it hits `list->next == NULL`

### `ll_text_stack *push_duplicate(ll_text_stack *stack)`
* add new node to front of list allocating memory for the struct
* set the pointer to the `ll_text` that is being pointed to by the stack
* use the duplicate to get the current state

### `ll_text_stack *push_empty(ll_text_stack *stack)`
* create a stack node that points to an `ll_text` list with just a single empty line

### `ll_text_stack *pop_stack(ll_text_stack *stack)`
* frees the memory of each element in the list pointed to 
* frees the node itself
* returns the previously stored `stack->next` 


# Added features:

### Copy and paste:
* Just grabs the text from the specified position and uses insert to insert it into the correct line

### Add:
* takes in a string and uses `strcat(stack->lines->text, new)` to add the string to the end.

### Exciting colors:
* Made things a little prettier with ANSI colors.

### Implimented Redo:
* Held onto the state of the text from undos to be restored if the user changes their mind

### Reverse:
* Just string reversal on a whole line
