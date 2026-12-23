#pragma once

typedef enum: int {
  token_type_invalid = 1,
  token_type_string = 1 << 1,
  token_type_number = 1 << 2,
  token_type_command = 1 << 3,
  token_type_argument = 1 << 4,
  token_type_empty = 1 << 5
} TokenType;
