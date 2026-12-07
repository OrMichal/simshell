#ifndef TOKEN_TYPE_H
#define TOKEN_TYPE_H

typedef enum {
  token_type_invalid = 0,
  token_type_string = 2,
  token_type_int = 3,
  token_type_command = 4
} TokenType;

#endif
