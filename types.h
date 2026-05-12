#ifndef TYPES_H
#define TYPES_H

#include "listing.h"
#include <string>
#include <vector>
using namespace std;

template <typename T> class Symbols;

enum Types { MISMATCH, INT_TYPE, REAL_TYPE, CHAR_TYPE, BOOL_TYPE, NONE };

Types checkAssignment(Types lValue, Types rValue, string message);
Types checkArithmetic(Types left, Types right);
Types checkRemainder(Types left, Types right);
Types checkRelational(Types left, Types right);
Types checkLogical(Types left, Types right);
Types checkNot(Types expr);
Types checkIfStatement(Types condition, Types thenType, Types elsifType, Types elseType);
Types checkWhen(Types condType, Types exprType);
Types checkFoldType(Types listType);
Types checkListElements(vector<Types> elements);
void checkListDeclaration(Types declared, Types actual);
void checkListSubscript(Types subscript);
void checkDuplicate(Symbols<Types>& table, string name, string kind);

#endif
