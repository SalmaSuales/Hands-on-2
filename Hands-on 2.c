#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef enum {
    q0, q1, q2, q3, q4, q5,
    q6, q7, q8, q9, q10,
    q11, q12, q13, qf, ERROR
} State;

int is_valid_value(const char *s) {
    if (!isalpha(s[0])) return 0;
    for (int i = 1; s[i]; i++) {
        if (!isalnum(s[i])) return 0;
    }
    return 1;
}

int validateJSON(const char *input) {
    State state = q0;
    int i = 0;
    int len = strlen(input);

    while (i <= len && state != ERROR && state != qf) {
        char c = (i < len) ? input[i] : '\0';
        
        switch (state) {
            case q0:
                if (c == '{') {
                    state = q1;
                    i++;
                } else state = ERROR;
                break;

            case q1:
                if (strncmp(&input[i], "\"employees\"", 11) == 0) {
                    state = q2;
                    i += 11;
                } else state = ERROR;
                break;

            case q2:
                if (c == ':') {
                    state = q3;
                    i++;
                } else state = ERROR;
                break;

            case q3:
                if (c == '[') {
                    state = q4;
                    i++;
                } else state = ERROR;
                break;

            case q4:
                if (c == '{') {
                    state = q5;
                    i++;
                } else state = ERROR;
                break;

            case q5:
                if (strncmp(&input[i], "\"firstName\"", 11) == 0) {
                    state = q6;
                    i += 11;
                } else state = ERROR;
                break;

            case q6:
                if (c == ':') {
                    i++;
                    if (input[i] == '\"') {
                        i++;
                        const char *start = &input[i];
                        while (i < len && input[i] != '\"') i++;
                        if (i >= len) {
                            state = ERROR;
                            break;
                        }
                        char buf[100];
                        int value_len = &input[i] - start;
                        strncpy(buf, start, value_len);
                        buf[value_len] = '\0';
                        if (!is_valid_value(buf)) {
                            state = ERROR;
                        } else {
                            state = q7;
                            i++;
                        }
                    } else state = ERROR;
                } else state = ERROR;
                break;

            case q7:
                if (c == ',') {
                    state = q8;
                    i++;
                } else state = ERROR;
                break;

            case q8:
                if (strncmp(&input[i], "\"lastName\"", 10) == 0) {
                    state = q9;
                    i += 10;
                } else state = ERROR;
                break;

            case q9:
                if (c == ':') {
                    i++;
                    if (input[i] == '\"') {
                        i++;
                        const char *start2 = &input[i];
                        while (i < len && input[i] != '\"') i++;
                        if (i >= len) {
                            state = ERROR;
                            break;
                        }
                        char buf2[100];
                        int value_len2 = &input[i] - start2;
                        strncpy(buf2, start2, value_len2);
                        buf2[value_len2] = '\0';
                        if (!is_valid_value(buf2)) {
                            state = ERROR;
                        } else {
                            state = q10;
                            i++;
                        }
                    } else state = ERROR;
                } else state = ERROR;
                break;

            case q10:
                if (c == '}') {
                    state = q11;
                    i++;
                } else state = ERROR;
                break;

            case q11:
                if (c == ',') {
                    state = q4;  // otro objeto
                    i++;
                } else if (c == ']') {
                    state = q12; // cierre arreglo
                    i++;
                } else state = ERROR;
                break;

            case q12:
                if (c == '}') {
                    state = q13;
                    i++;
                } else state = ERROR;
                break;

            case q13:
                if (i == len) {
                    state = qf;
                } else state = ERROR;
                break;

            default:
                state = ERROR;
        }
    }
    return state == qf;
}

int main() {
    const char *json =
        "{"
        "\"employees\":["
        "{\"firstName\":\"John\",\"lastName\":\"Doe\"},"
        "{\"firstName\":\"Anna\",\"lastName\":\"Smith\"},"
        "{\"firstName\":\"Peter\",\"lastName\":\"Jones\"}"
        "]"
        "}";

    if (validateJSON(json)) {
        printf("JSON válido \n");
    } else {
        printf("JSON inválido \n");
    }
    return 0;
}