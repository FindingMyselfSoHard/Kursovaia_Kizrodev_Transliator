#ifndef SYNTAXANALYSIS_H
#define SYNTAXANALYSIS_H

#include <map>
#include <cctype>
#include <iomanip>
#include <fstream>
#include <QString>
#include "SecondLex.h"

using namespace std;

class TreeNode {
public:
    char value;
    TreeNode* left;
    TreeNode* right;

    TreeNode(char val) : value(val), left(nullptr), right(nullptr) {}
};

class Tree {
private:
    TreeNode* root;

public:
    Tree() : root(nullptr) {}

    ~Tree() {
        destroyTree(root);
    }

    void insert(char value) {
        root = insertRec(root, value);
    }

    bool isEmpty() const {
        return root == nullptr;
    }

    char getRootValue() const {
        if (isEmpty()) {
            throw std::underflow_error("Tree is empty");
        }
        return root->value;
    }

    void removeRoot() {
        if (isEmpty()) {
            throw std::underflow_error("Tree underflow");
        }
        TreeNode* temp = root;
        if (root->left) {
            root = root->left;
        } else {
            root = root->right;
        }
        delete temp;
    }

private:
    TreeNode* insertRec(TreeNode* node, char value) {
        if (node == nullptr) {
            return new TreeNode(value);
        }
        if (value < node->value) {
            node->left = insertRec(node->left, value);
        } else {
            node->right = insertRec(node->right, value);
        }
        return node;
    }

    void destroyTree(TreeNode* node) {
        if (node) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }
};

class SyntaxAnalysisAutomaton : FiniteAutomaton
{
public:

    enum TokenType {
        IDENTIFIER, NUMBER, ASSIGN, OPERATOR, LPAREN, RPAREN, SEMICOLON, ERROR, ENDSYN, START_ASSIGN, START_HEX, X_OF_HEX, HEX, COMM
    };

    SyntaxAnalysisAutomaton()
    {
        currentType = IDENTIFIER;
        initializeTransitions();
    }

    TokenType getCurrentToken () {
        return currentType;
    }

    void setCurrentToken (TokenType type) {
        currentType = type;
    }
    bool getResultOfAnalysis() {
        if (currentType == ERROR) {
            return false;
        }
        return true;
    }
    void defineTheSyntax(QVector<State> state)
    {
        savedQstrTokens.clear();
        savedString.clear();
        states = state;
        Tree chek_par;
        int i = 0;
        savedQstrTokens += tokenToString(currentType);

        while (true)
        {
            if (i + 1 >= states.size())
            {
                currentType = ENDSYN;
                break;
            }

            currentType = getNextState(states[i], states[i + 1]);
            savedQstrTokens += " " + tokenToString(currentType);

            if (currentType == LPAREN) {
                chek_par.insert('(');
            }
            else if (currentType == RPAREN) {
                if (chek_par.isEmpty() || chek_par.getRootValue() != '(') {
                    currentType = ERROR;
                    savedQstrTokens += " " + tokenToString(currentType);
                    break;
                }
                chek_par.removeRoot();
            }

            if (currentType == ERROR) {
                break;
            }

            i++;
        }
        if (currentType == ENDSYN || states[i + 1] == S6)
            if (chek_par.isEmpty())
            {
                currentType = IDENTIFIER;
                savedString += "End of processing.\n";
            }
            else {
                currentType = ERROR;
                savedString += "Number of parentasis is not the same!\n";
            }
        else
            savedString += "Unexpected input. Current state: " + tokenToString(currentType) + '\n';
    }

    QString getString() {
        return savedQstrTokens;
    }

    QString getResultString() {
        return savedString;
    }

    QString tokenToString(TokenType state) {
        switch (state) {
        case IDENTIFIER: return "IDENTIFIER";
        case START_ASSIGN: return "START_ASSIGN";
        case ASSIGN: return "ASSIGN";
        case LPAREN: return "LPAREN";
        case RPAREN: return "RPAREN";
        case OPERATOR: return "OPERATOR";
        case NUMBER: return "NUMBER";
        case SEMICOLON: return "SEMICOLON";
        case ERROR: return "ERROR";
        case ENDSYN: return "END";
        case START_HEX: return "START_HEX";
        case X_OF_HEX: return "X_OF_HEX";
        case HEX: return "HEX";
        case COMM: return "COMM";
        default: return "UNKNOWN";
        }
    }

private:
    QVector<State> states;
    TokenType currentType;
    std::unordered_map<State, std::unordered_map<State, std::unordered_map<TokenType, TokenType>>> transitions;
    QString savedString;
    QString savedQstrTokens;

    void initializeTransitions()
    {
        vector<TokenType> tokens;
        tokens.push_back(NUMBER);
        tokens.push_back(HEX);
        tokens.push_back(OPERATOR);
        tokens.push_back(LPAREN);

        transitions[S0][S15][IDENTIFIER] = IDENTIFIER;
        transitions[S15][S15][IDENTIFIER] = START_ASSIGN;
        transitions[S15][S5][START_ASSIGN] = ASSIGN;

        // S1
        transitions[S1][S0][IDENTIFIER] = ERROR;

        // S2
        for (TokenType tr : tokens) {
            transitions[S2][S16][tr] = RPAREN;
            transitions[S2][S2][tr] = NUMBER;
            transitions[S2][S12][tr] = OPERATOR;
            transitions[S2][S10][tr] = OPERATOR;
            transitions[S2][S6][tr] = ENDSYN;
        }
        transitions[S2][S2][HEX] = HEX;

        // S4 LPAREN
        transitions[S4][S16][LPAREN] = RPAREN;
        transitions[S4][S2][LPAREN] = NUMBER;
        transitions[S4][S14][LPAREN] = IDENTIFIER;
        transitions[S4][S13][LPAREN] = START_HEX;
        transitions[S4][S4][LPAREN] = LPAREN;

        // S5 ASSIGN
        transitions[S5][S2][ASSIGN] = NUMBER;
        transitions[S5][S4][ASSIGN] = LPAREN;
        transitions[S5][S13][ASSIGN] = START_HEX;
        transitions[S5][S14][ASSIGN] = IDENTIFIER;

        // S6 END
        transitions[S6][S0][ENDSYN] = ENDSYN;
        transitions[S6][S9][ENDSYN] = COMM;

        // S7
        transitions[S7][S2][X_OF_HEX] = HEX;

        // S8
        transitions[S8][S11][COMM] = COMM;
        transitions[S8][S6][COMM] = ENDSYN;

        // S9
        transitions[S9][S11][COMM] = COMM;
        transitions[S9][S17][COMM] = COMM;

        // S10
        for (TokenType tr : tokens) {
            transitions[S10][S2][tr] = NUMBER;
            transitions[S10][S14][tr] = IDENTIFIER;
            transitions[S10][S13][tr] = START_HEX;
            transitions[S10][S4][tr] = LPAREN;
        }

        // 11
        transitions[S11][S8][COMM] = COMM;
        transitions[S11][S11][COMM] = COMM;

        // 12
        for (TokenType tr : tokens) {
            transitions[S12][S2][tr] = NUMBER;
            transitions[S12][S14][tr] = IDENTIFIER;
            transitions[S12][S13][tr] = START_HEX;
            transitions[S12][S4][tr] = LPAREN;
        }

        // 13
        transitions[S13][S2][START_HEX] = NUMBER;
        transitions[S13][S14][START_HEX] = IDENTIFIER;
        transitions[S13][S16][START_HEX] = RPAREN;
        transitions[S13][S7][START_HEX] = X_OF_HEX;
        transitions[S13][S12][START_HEX] = OPERATOR;
        transitions[S13][S10][START_HEX] = OPERATOR;
        transitions[S13][S6][START_HEX] = ENDSYN;

        // S14
        transitions[S14][S12][IDENTIFIER] = OPERATOR;
        transitions[S14][S10][IDENTIFIER] = OPERATOR;
        transitions[S14][S16][IDENTIFIER] = RPAREN;
        transitions[S14][S6][IDENTIFIER] = ENDSYN;

        // S15
        transitions[S6][S15][ENDSYN] = IDENTIFIER;
        transitions[S15][S15][START_ASSIGN] = START_ASSIGN;
        transitions[S15][S5][START_ASSIGN] = ASSIGN;
        transitions[S15][S6][START_ASSIGN] = ENDSYN;

        // S16
        transitions[S16][S6][RPAREN] = ENDSYN;
        transitions[S16][S12][RPAREN] = OPERATOR;
        transitions[S16][S10][RPAREN] = OPERATOR;

        // S17
        transitions[S17][S17][COMM] = COMM;
        transitions[S17][S0][COMM] = ENDSYN;
    }

    TokenType getNextState(State state, State input) {
        if (transitions[state].find(input) != transitions[state].end()) {
            return transitions[state][input][currentType];
        }
        return ERROR; // Default error state
    }
};

#endif // SYNTAXANALYSIS_H
