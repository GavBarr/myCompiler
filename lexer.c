#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"

#define MAX_TOKENS 1000
const char *TK_CONSTANTS = "0123456789\0";
const char *TK_KEYWORDS = "if elseif else while for return do int str\0";
const char *TK_OPERATORS = "+ - * / = ==\0";

static int assignTokenType(char *type_word, struct token *t);
static int checkForOperator(char *type_word, struct token *t);
static int checkForKeyowrd(char *type_word, struct token *t);

int tokenizeText(char *text, struct tokenList *tokens)
{


	int text_length = strlen(text);
	
	if (!text_length) return -1;

	/*we are statically declaring the token array size, for now. i will create a dynamic method*/	 
	int offset = 0;
	int num_tokens = 0;
	
	while(text_length > 0)
	{
		int len = 0;// + offset;	

		while(text[len + offset]!= ' ')
		{
			len++;
		}
		
		char *type_word = malloc(len);
		for(int i = 0; i < len; i++)
		{
			type_word[i] = text[i + offset];	
		}

		offset = len + 1;//we +1 to account for the whitespace
	
		struct token *tok = malloc(sizeof(struct token)); 
		if (assignTokenType(type_word, tok) != 0) return -1;

		tokens[num_tokens].t = tok;
		num_tokens++;
		free(type_word);

		text_length -= len + 1; //we +1 to account for the whitespace
		
	
	}		

	 return 0;

}

/* assignTokenType examines the parse type word and determined what token type should be used for the symbol
 *
 * a more brute force method is used, that iterates through all possibilities until one or none is found
 */
static int assignTokenType(char *type_word, struct token *t)
{
	if(strlen(type_word) <= 0) return -1; //err_handle : this exception needs to be caught
	
	if(checkForOperator(type_word, t) == 0) return 0;
	//if(checkForKeyword(type_word, t) == 0) return 0;
	//if(checkForConstant(type_word, t) == 0) return 0;

	if (strcmp(type_word, "+") == 0)
	{

		t->type = "OPERATOR";
		return 0;
	}
	
	return -1;

}	


static int checkForOperator(char *type_word, struct token *t)
{
	int cur_position = 0;
	int len = strlen(type_word);
		
	
	while(TK_OPERATORS[cur_position] != '\0')
	{
		char complete_symbol[3]; //we define the the max character lenght as 3, because of the \0
		int index = 0;
		while(TK_OPERATORS[cur_position] != ' ')
		{	
			complete_symbol[index] = TK_OPERATORS[cur_position];
			printf("%c\n",complete_symbol[index]);	
			index++;	
			cur_position++;
		}
		
		//printf("%s\n",type_word);	
		//printf("%s\n",complete_symbol);	
		if(strcmp(complete_symbol, type_word) == 0)
		{	
			t->type = "OPERAND";
			strcpy(t->symbol, complete_symbol); //we use complete_symbol for simply the fact of the \0 terminator
			return 0; //success, we have found the matching symbol
		}
		cur_position++; //increment past the whitespace ' '
	}

	return -1;
}

static int checkForKeyword(char *type_word, struct token *t)
{

	return -1;
}

