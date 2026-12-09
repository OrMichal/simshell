#pragma once

typedef enum {
  token_type_invalid = 0,
  token_type_string = 2,
  token_type_number = 3,
  token_type_command = 4,
  token_type_argument = 5
} TokenType;
