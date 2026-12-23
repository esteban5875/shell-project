#pragma once

typedef enum {
    EXIT_BUILT_IN,
    ECHO_BUILT_IN,
    TYPE_BUILT_IN,
    PWD_BUILT_IN,
    CD_BUILT_IN,
    UNKNOWN_BUILT_IN
} Built_in_names;

typedef struct {
    const char* string_name;
    Built_in_names name; 
} Built_in;