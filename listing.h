#ifndef LISTING_H
#define LISTING_H

#include <string>
using namespace std;

enum ErrorCategories {
    LEXICAL,
    SYNTAX,
    GENERAL_SEMANTIC,
    DUPLICATE_IDENTIFIER,
    UNDECLARED
};

void firstLine();
void nextLine();
void markCommentLine();
int lastLine();
void appendError(ErrorCategories errorCategory, string message);
void displayErrors();
bool isCommentLine();
void clearCommentFlag();

#endif
