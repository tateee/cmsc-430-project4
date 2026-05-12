#include "types.h"
#include "symbols.h"
#include "listing.h"
using namespace std;

Types checkAssignment(Types lValue, Types rValue, string message) {
    if (rValue == MISMATCH) return lValue;
    if (lValue == INT_TYPE && rValue == REAL_TYPE)
        appendError(GENERAL_SEMANTIC, "Illegal Narrowing " + message);
    else if (lValue != rValue)
        appendError(GENERAL_SEMANTIC, "Type Mismatch on " + message);
    return lValue;
}

Types checkArithmetic(Types left, Types right) {
    if ((left == INT_TYPE || left == REAL_TYPE) &&
        (right == INT_TYPE || right == REAL_TYPE))
        return (left == REAL_TYPE || right == REAL_TYPE) ? REAL_TYPE : INT_TYPE;
    appendError(GENERAL_SEMANTIC, "Numeric Type Required");
    return MISMATCH;
}

Types checkRemainder(Types left, Types right) {
    if (left == INT_TYPE && right == INT_TYPE) return INT_TYPE;
    appendError(GENERAL_SEMANTIC, "Remainder Operator Requires Integer Operands");
    return MISMATCH;
}

Types checkLogical(Types left, Types right) {
    if (left == BOOL_TYPE && right == BOOL_TYPE) return BOOL_TYPE;
    appendError(GENERAL_SEMANTIC, "Boolean Type Required");
    return MISMATCH;
}

Types checkRelational(Types left, Types right) {
    if (left == MISMATCH || right == MISMATCH) return MISMATCH;
    if ((left == INT_TYPE || left == REAL_TYPE || left == CHAR_TYPE) &&
        (right == INT_TYPE || right == REAL_TYPE || right == CHAR_TYPE))
        return BOOL_TYPE;
    appendError(GENERAL_SEMANTIC, "Relational Type Mismatch");
    return MISMATCH;
}

Types checkNot(Types expr) {
    if (expr == BOOL_TYPE) return BOOL_TYPE;
    appendError(GENERAL_SEMANTIC, "Boolean Type Required");
    return MISMATCH;
}

Types checkIfStatement(Types condition, Types thenType, Types elsifType, Types elseType) {
    if (condition != BOOL_TYPE)
        appendError(GENERAL_SEMANTIC, "If condition must be Boolean");
    if (thenType == MISMATCH || elsifType == MISMATCH || elseType == MISMATCH)
        return MISMATCH;
    if (!(thenType == elsifType && elsifType == elseType))
        appendError(GENERAL_SEMANTIC, "If-Elsif-Else Type Mismatch");
    return thenType;
}

Types checkWhen(Types condType, Types exprType) {
    if (condType == MISMATCH || exprType == MISMATCH) return MISMATCH;
    if (condType != exprType)
        appendError(GENERAL_SEMANTIC, "When Types Mismatch");
    return condType;
}

Types checkFoldType(Types listType) {
    if (listType == MISMATCH) return MISMATCH;
    if (listType != INT_TYPE && listType != REAL_TYPE) {
        appendError(GENERAL_SEMANTIC, "Fold Requires A Numeric List");
        return MISMATCH;
    }
    return listType;
}

Types checkListElements(vector<Types> elements) {
    if (elements.empty()) return MISMATCH;
    Types firstType = elements[0];
    for (Types t : elements) {
        if (t != firstType) {
            appendError(GENERAL_SEMANTIC, "List Element Types Do Not Match");
            return MISMATCH;
        }
    }
    return firstType;
}

void checkListDeclaration(Types declared, Types actual) {
    if (actual == MISMATCH) return;
    if (declared != actual)
        appendError(GENERAL_SEMANTIC, "List Type Does Not Match Element Types");
}

void checkListSubscript(Types subscript) {
    if (subscript != INT_TYPE)
        appendError(GENERAL_SEMANTIC, "List Index Must Be Integer");
}

void checkDuplicate(Symbols<Types>& table, string name, string kind) {
    if (table.contains(name))
        appendError(DUPLICATE_IDENTIFIER, "Duplicate " + kind + " " + name);
}
