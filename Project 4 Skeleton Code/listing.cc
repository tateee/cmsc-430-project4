#include <cstdio>
#include <string>
#include <vector>
#include "listing.h"
using namespace std;

static int lineNumber;
static int lexicalErrors;
static int syntaxErrors;
static int semanticErrors;
static bool lineIsComment = false;
static string currentLine = "";

struct Error {
    ErrorCategories category;
    string message;
};
static vector<Error> pendingErrors;

void firstLine() {
    lineNumber = 1;
    lexicalErrors = syntaxErrors = semanticErrors = 0;
    currentLine.clear();
    pendingErrors.clear();
}

void nextLine() {
    if (!currentLine.empty()) {
        printf("%4d  %s\n", lineNumber, currentLine.c_str());
        currentLine.clear();
    } else {
        printf("%4d\n", lineNumber);
    }

    for (auto &err : pendingErrors) {
        switch (err.category) {
            case LEXICAL:
                printf("Lexical Error, %s\n", err.message.c_str());
                break;
            case SYNTAX:
                printf("Syntax Error, %s\n", err.message.c_str());
                break;
            default:
                printf("Semantic Error, %s\n", err.message.c_str());
                break;
        }
    }
    pendingErrors.clear();

    lineNumber++;
    lineIsComment = false;
}

void markCommentLine() { lineIsComment = true; }

int lastLine() {
    if (!currentLine.empty()) {
        printf("%4d  %s\n", lineNumber, currentLine.c_str());
        currentLine.clear();
    }
    for (auto &err : pendingErrors) {
        switch (err.category) {
            case LEXICAL:
                printf("Lexical Error, %s\n", err.message.c_str());
                break;
            case SYNTAX:
                printf("Syntax Error, %s\n", err.message.c_str());
                break;
            default:
                printf("Semantic Error, %s\n", err.message.c_str());
                break;
        }
    }
    pendingErrors.clear();
    return lineNumber;
}

void appendError(ErrorCategories errorCategory, string message) {
    switch (errorCategory) {
        case LEXICAL: lexicalErrors++; break;
        case SYNTAX:  syntaxErrors++; break;
        default:      semanticErrors++; break;
    }
    pendingErrors.push_back({errorCategory, message});
}

void displayErrors() {
    printf("Lexical Errors %d\n", lexicalErrors);
    printf("Syntax Errors %d\n", syntaxErrors);
    printf("Semantic Errors %d\n", semanticErrors);
}

bool isCommentLine() { return lineIsComment; }
void clearCommentFlag() { lineIsComment = false; }

extern "C" void addCharToLine(const char* text) { currentLine += text; }
