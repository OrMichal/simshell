#pragma once

#include "token/def.h"
#include "../core/app/app-context/def.h"
#include "../parsers/ast/def.h"
#include "../dict/def.h"

Token tokenize_str(str *__str, TokenDictionary *dict);
