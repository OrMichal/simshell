#pragma once

typedef enum: int {
  error_none = 1,
  error_not_found = 2,
  error_invalid_arguments = 3,
  error_nullptr_argument = 4,
  error_invalid_operation = 5,
  error_undeclared_operation = 6,
  error_invalid_syntax = 7,
} Error;
