#include "lexer.h"
#include <string.h>	
#include <stdio.h>
#include <stdlib.h>


int main(void)
{
	char *text = "+ - / ";//malloc(sizeof(char) * 2);
	
	struct tokenList *token_list = malloc(1000);

	tokenizeText(text, token_list);
	
	int index = 0;
	while(token_list[index].t != NULL)
	{
		//printf("%s\n",token_list[index].t->type);	
		//printf("%s\n",token_list[index].t->symbol);	
		index++;
	}
	return 0;
}
