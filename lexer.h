#ifndef LEXER_H
#define LEXER_H

struct tokenList{
	struct token *t;
};

struct token{
	char *type;
	char symbol[100];
};

int tokenizeText(char *text, struct tokenList *tokens);

#endif
