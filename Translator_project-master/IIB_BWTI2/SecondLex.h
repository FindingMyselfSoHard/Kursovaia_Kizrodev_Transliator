#ifndef SECONDLEX_H
#define SECONDLEX_H

#include <QString>
#include <unordered_map>
#include <string>

class FiniteAutomaton {
public:
    enum State {
        S0, S1, S2, S3, S4, S5, S6, S7, S8, S9, S10,
        S11, S12, S13, S14, S15, S16, S17, END
    };

    FiniteAutomaton() {
        currentState = S0;
        initializeTransitions();
    }

    void processInput(const std::string& input) {
        result.clear();
        state.clear();
        if (currentState == S1)
            currentState = S0;
        for (char c : input) {
            if (c == ' ') {
                // Пропускаем пробелы
                continue;
            }

            currentState = getNextState(currentState, c);

            if (currentState == END) {
                state.append(currentState);
                break;
            }
            state.append(currentState);
        }

        if (currentState == END || currentState == S6) {
            currentState = S0;
            result += "End of processing.\n";
        }
        else {
            result += "Unexpected input. Current state: " + stateToString(currentState) + '\n';
        }
    }

    QString getString() {
        return result;
    }

    QVector<State> getVector() {
        return state;
    }


private:
    State currentState;
    QVector<State> state;
    QString result;

    // Map of transitions
    std::unordered_map<State, std::unordered_map<char, State>> transitions;

    void initializeTransitions() {
        // Define transitions for state S0 as an example

        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S0][ch] = S15;
        }
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            transitions[S0][ch] = S15;
        }

        //15
        transitions[S15][':'] = S15;
        transitions[S15]['='] = S5;


        //12
        for (char ch = '1'; ch <= '9'; ++ch) {
            transitions[S12][ch] = S2;
        }
        transitions[S12]['('] = S4;

        //2
        for (char ch = '0'; ch <= '9'; ++ch) {
            transitions[S2][ch] = S2;
        }
        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S2][ch] = S14;
        }
        transitions[S2]['+'] = S12;
        transitions[S2]['-'] = S12;
        transitions[S2]['*'] = S12;
        transitions[S2]['/'] = S10;
        transitions[S2]['('] = S1;
        transitions[S2][')'] = S16;
        transitions[S2][';'] = S6;

        //4
        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S4][ch] = S14;
        }
        transitions[S4]['0'] = S13;
        for (char ch = '1'; ch <= '9'; ++ch) {
            transitions[S4][ch] = S2;
        }
        transitions[S4]['('] = S4;
        transitions[S4][')'] = S16;

        //5
        transitions[S5]['0'] = S13;
        for (char ch = '1'; ch <= '9'; ++ch) {
            transitions[S5][ch] = S2;
        }
        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S5][ch] = S14;
        }
        transitions[S5]['('] = S4;


        //6
        transitions[S6]['/'] = S9;
        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S6][ch] = S15;
        }
        //7
        for (char ch = 'A'; ch <= 'F'; ++ch) {
            transitions[S7][ch] = S2;
        }
        for (char ch = '0'; ch <= '9'; ++ch) {
            transitions[S7][ch] = S2;
        }

        //8
        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S8][ch] = S11;
        }
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            transitions[S8][ch] = S11;
        }
        for (char ch = '0'; ch <= '9'; ++ch) {
            transitions[S8][ch] = S11;
        }
        transitions[S8]['+'] = S11;
        transitions[S8]['-'] = S11;
        transitions[S8]['*'] = S11;
        transitions[S8]['/'] = S6;
        transitions[S8]['('] = S11;
        transitions[S8][')'] = S11;
        transitions[S8][';'] = S11;

        //9
        transitions[S9]['*'] = S11;
        transitions[S9]['/'] = S17;

        //10
        for (char ch = '1'; ch <= '9'; ++ch) {
            transitions[S10][ch] = S2;
        }
        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S10][ch] = S14;
        }
        transitions[S10]['+'] = S12;
        transitions[S10]['-'] = S12;
        transitions[S10]['*'] = S11;
        transitions[S10]['/'] = S17;
        transitions[S10]['('] = S4;
        transitions[S10][')'] = S16;

        //11
        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S11][ch] = S11;
        }
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            transitions[S11][ch] = S11;
        }
        for (char ch = '0'; ch <= '9'; ++ch) {
            transitions[S11][ch] = S11;
        }
        transitions[S11]['+'] = S11;
        transitions[S11]['-'] = S11;
        transitions[S11]['*'] = S8;
        transitions[S11]['/'] = S11;
        transitions[S11]['('] = S11;
        transitions[S11][')'] = S11;
        transitions[S11][';'] = S11;


        //12
        transitions[S12]['0'] = S13;
        for (char ch = '1'; ch <= '9'; ++ch) {
            transitions[S12][ch] = S2;
        }
        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S12][ch] = S14;
        }
        transitions[S12]['('] = S4;

        //13
        transitions[S13]['0'] = S2;
        for (char ch = '1'; ch <= '9'; ++ch) {
            transitions[S13][ch] = S2;
        }
        transitions[S13]['x'] = S7;
        transitions[S13]['+'] = S12;
        transitions[S13]['-'] = S12;
        transitions[S13]['*'] = S12;
        transitions[S13]['/'] = S10;
        transitions[S13]['('] = S1;
        transitions[S13][')'] = S16;
        transitions[S13][';'] = S6;

        //14
        transitions[S14]['x'] = S7;
        transitions[S14]['+'] = S12;
        transitions[S14]['-'] = S12;
        transitions[S14]['*'] = S12;
        transitions[S14]['/'] = S10;
        transitions[S14]['('] = S4;
        transitions[S14][')'] = S16;
        transitions[S14][';'] = S6;

        //16
        transitions[S16]['x'] = S7;
        transitions[S16]['+'] = S12;
        transitions[S16]['-'] = S12;
        transitions[S16]['*'] = S12;
        transitions[S16]['/'] = S10;
        transitions[S16]['('] = S4;
        transitions[S16][')'] = S16;
        transitions[S16][';'] = S6;

        //17
        for (char ch = 'a'; ch <= 'z'; ++ch) {
            transitions[S17][ch] = S17;
        }
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            transitions[S17][ch] = S17;
        }
        for (char ch = '0'; ch <= '9'; ++ch) {
            transitions[S17][ch] = S17;
        }
        transitions[S17]['+'] = S17;
        transitions[S17]['-'] = S17;
        transitions[S17]['*'] = S17;
        transitions[S17]['/'] = S17;
        transitions[S17]['('] = S17;
        transitions[S17][')'] = S17;
        transitions[S17][';'] = S17;
        transitions[S17]['\n'] = S0;

    }

    State getNextState(State state, char input) {
        if (transitions[state].find(input) != transitions[state].end()) {
            return transitions[state][input];
        }
        return S1; // Default error state
    }

    std::string stateToString(State state) {
        switch (state) {
        case S0: return "S0";
        case S1: return "S1";
        case S2: return "S2";
        case S3: return "S3";
        case S4: return "S4";
        case S5: return "S5";
        case S6: return "S6";
        case S7: return "S7";
        case S8: return "S8";
        case S9: return "S9";
        case S10: return "S10";
        case S11: return "S11";
        case S12: return "S12";
        case S13: return "S13";
        case S14: return "S14";
        case S15: return "S15";
        case S16: return "S16";
        case S17: return "S17";
        case END: return "END";
        default: return "UNKNOWN";
        }
    }
};


#endif // SECONDLEX_H
