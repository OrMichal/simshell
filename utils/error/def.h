#pragma once

typedef enum: int {
  error_none = 1,
  error_not_found = 1 << 1,
  error_invalid_arguments = 1 << 2,
  error_nullptr_argument = 1 << 3,
  error_invalid_operation = 1 << 4,
  error_undeclared_operation = 1 << 5
} Error;
