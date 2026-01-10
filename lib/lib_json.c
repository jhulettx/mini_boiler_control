#include <string.h>

#include "lib_json.h"

/**
 * JSON type identifier. Basic types are:
 *  o Object
 *  o Array
 *  o str
 *  o Other primitive: number, boolean (TRUE/FALSE) or null
 */
typedef enum
{
    JSMN_UNDEFINED = 0,
    JSMN_OBJECT = 1,
    JSMN_ARRAY = 2,
    JSMN_STR = 3,
    JSMN_PRIMITIVE = 4
} jsmntype_t;

enum jsmnerr
{
    /* Not enough tokens were provided */
    JSMN_ERROR_NOMEM = -1,
    /* Invalid character inside JSON string */
    JSMN_ERROR_INVAL = -2,
    /* The string is not a full JSON packet, more bytes expected */
    JSMN_ERROR_PART = -3
};

/**
 * JSON token description.
 * type     type (object, array, string etc.)
 * start    start position in JSON data string
 * end      end position in JSON data string
 */
typedef struct
{
    uint16_t type;
    int16_t start;
    int16_t end;
    int16_t size;
#ifdef JSMN_PARENT_LINKS
    int parent;
#endif
} jsmntok_t;

/**
 * JSON parser. Contains an array of token blocks available. Also stores
 * the string being parsed now and current position in that string
 */
typedef struct
{
    uint16_t pos;     /* offset in the JSON string */
    uint16_t toknext; /* next token to allocate */
    int16_t toksuper; /* superior token node, e.g parent object or array */
} jsmn_parser_t;

void jsmn_init(jsmn_parser_t *tokenParser);
int jsmn_parse_tokens(jsmn_parser_t *tokenParser, const char *js, size_t len, jsmntok_t *tokens, unsigned int num_tokens);
jsmntok_t *jsmn_alloc_token(jsmn_parser_t *tokenParser, jsmntok_t *tokens, size_t num_tokens);
void jsmn_fill_token(jsmntok_t *token, jsmntype_t type, int start, int end);
int jsmn_parse_primitive(jsmn_parser_t *tokenParser, const char *js, size_t len, jsmntok_t *tokens, size_t num_tokens);
void jsmn_init(jsmn_parser_t *tokenParser);
int equate(const char *json, jsmntok_t *tok, const char *s);
int jsmn_parse_string(jsmn_parser_t *tokenParser, const char *js, size_t len, jsmntok_t *tokens, size_t num_tokens);

/**
 * Creates a new parser based over a given  buffer with an array of tokens
 * available.
 */
void jsmn_init(jsmn_parser_t *tokenParser)
{
    tokenParser->pos = 0;
    tokenParser->toknext = 0;
    tokenParser->toksuper = -1;
}

int equate(const char *json, jsmntok_t *tok, const char *s)
{
    if (tok->type == JSMN_STR && (int)strlen(s) == tok->end - tok->start &&
        strncmp(json + tok->start, s, tok->end - tok->start) == 0)
    {
        return 0;
    }
    return -1;
}

jsmntok_t *jsmn_alloc_token(jsmn_parser_t *tokenParser, jsmntok_t *tokens, size_t num_tokens)
{
    jsmntok_t *tok;
    if (tokenParser->toknext >= num_tokens)
    {
        return NULL;
    }
    tok = &tokens[tokenParser->toknext++];
    tok->start = tok->end = -1;
    tok->size = 0;
#ifdef JSMN_PARENT_LINKS
    tok->parent = -1;
#endif
    return tok;
}

/**
 * Fills token type and boundaries.
 */
void jsmn_fill_token(jsmntok_t *token, jsmntype_t type, int start, int end)
{
    token->type = type;
    token->start = start;
    token->end = end;
    token->size = 0;
}

/**
 * Fills next available token with JSON primitive.
 */
int jsmn_parse_primitive(jsmn_parser_t *tokenParser, const char *js, size_t len, jsmntok_t *tokens, size_t num_tokens)
{
    jsmntok_t *token;
    int start;

    start = tokenParser->pos;

    for (; ((tokenParser->pos < len) && (js[tokenParser->pos] != '\0')); tokenParser->pos++)
    {
        switch (js[tokenParser->pos])
        {
#ifndef JSMN_STRICT
            /* In strict mode primitive must be followed by "," or "}" or "]" */
        case ':':
#endif
        case '\t':
        case '\r':
        case '\n':
        case ' ':
        case ',':
        case ']':
        case '}':
            goto found;
        }
        if (js[tokenParser->pos] < 32 || js[tokenParser->pos] >= 127)
        {
            tokenParser->pos = start;
            // print_error("Invalid Char");
            return JSMN_ERROR_INVAL;
        }
    }
#ifdef JSMN_STRICT
    /* In strict mode primitive must be followed by a comma/object/array */
    tokenParser->pos = start;
    return JSMN_ERROR_PART;
#endif

found:
    if (tokens == NULL)
    {
        tokenParser->pos--;
        return 0;
    }
    token = jsmn_alloc_token(tokenParser, tokens, num_tokens);
    if (token == NULL)
    {
        tokenParser->pos = start;
        // print_error("token alloc failed 1");
        return JSMN_ERROR_NOMEM;
    }
    jsmn_fill_token(token, JSMN_PRIMITIVE, start, tokenParser->pos);
#ifdef JSMN_PARENT_LINKS
    token->parent = tokenParser->toksuper;
#endif
    tokenParser->pos--;
    return 0;
}

/**
 * Fills next token with JSON string.
 */
int jsmn_parse_string(jsmn_parser_t *tokenParser, const char *js, size_t len, jsmntok_t *tokens, size_t num_tokens)
{
    jsmntok_t *token;

    int start = tokenParser->pos;

    tokenParser->pos++;

    /* Skip starting quote */
    for (; ((tokenParser->pos < len) && (js[tokenParser->pos] != '\0')); tokenParser->pos++)
    {
        char c = js[tokenParser->pos];

        /* Quote: end of string */
        if (c == '\"')
        {
            if (tokens == NULL)
            {
                return 0;
            }
            token = jsmn_alloc_token(tokenParser, tokens, num_tokens);
            if (token == NULL)
            {
                tokenParser->pos = start;
                // print_error("token alloc failed 2");
                return JSMN_ERROR_NOMEM;
            }
            jsmn_fill_token(token, JSMN_STR, start + 1, tokenParser->pos);
#ifdef JSMN_PARENT_LINKS
            token->parent = tokenParser->toksuper;
#endif
            return 0;
        }

        /* Backslash: Quoted symbol expected */
        if (c == '\\' && tokenParser->pos + 1 < len)
        {
            int i;
            tokenParser->pos++;
            switch (js[tokenParser->pos])
            {
                /* Allowed escaped symbols */
            case '\"':
            case '/':
            case '\\':
            case 'b':
            case 'f':
            case 'r':
            case 'n':
            case 't':
                break;
                /* Allows escaped symbol \uXXXX */
            case 'u':
                tokenParser->pos++;
                for (i = 0; ((i < 4) && (tokenParser->pos < len) && (js[tokenParser->pos] != '\0')); i++)
                {
                    /* If it isn't a hex character we have an error */
                    if (!((js[tokenParser->pos] >= 48 && js[tokenParser->pos] <= 57) || /* 0-9 */
                          (js[tokenParser->pos] >= 65 && js[tokenParser->pos] <= 70) || /* A-F */
                          (js[tokenParser->pos] >= 97 && js[tokenParser->pos] <= 102))) /* a-f */
                    {
                        tokenParser->pos = start;
                        // print_error("Not hex value");
                        return JSMN_ERROR_INVAL;
                    }
                    tokenParser->pos++;
                }
                tokenParser->pos--;
                break;
                /* Unexpected symbol */
            default:
                tokenParser->pos = start;
                // print_error("Unexpected Symbol");
                return JSMN_ERROR_INVAL;
            }
        }
    }
    tokenParser->pos = start;
    return JSMN_ERROR_PART;
}

/**
 * Parse JSON string and fill tokens.
 */
int jsmn_parse_tokens(jsmn_parser_t *tokenParser, const char *js, size_t len, jsmntok_t *tokens, unsigned int num_tokens)
{
    int r;
    int i;
    jsmntok_t *token;
    int count = 0; // tokenParser->toknext;

    for (; tokenParser->pos < len && js[tokenParser->pos] != '\0'; tokenParser->pos++)
    {
        char c;
        jsmntype_t type;

        c = js[tokenParser->pos];

        switch (c)
        {
        case '{':
        case '[':
            count++;
            if (tokens == NULL)
            {
                break;
            }
            token = jsmn_alloc_token(tokenParser, tokens, num_tokens);
            if (token == NULL)
            {
                // print_error("token alloc failed 3");
                return JSMN_ERROR_NOMEM;
            }
            if (tokenParser->toksuper != -1)
            {
                tokens[tokenParser->toksuper].size++;
#ifdef JSMN_PARENT_LINKS
                token->parent = tokenParser->toksuper;
#endif
            }
            token->type = (c == '{' ? JSMN_OBJECT : JSMN_ARRAY);
            token->start = tokenParser->pos;
            tokenParser->toksuper = tokenParser->toknext - 1;
            break;
        case '}':
        case ']':
            if (tokens == NULL)
                break;
            type = (c == '}' ? JSMN_OBJECT : JSMN_ARRAY);
#ifdef JSMN_PARENT_LINKS
            if (tokenParser->toknext < 1)
            {
                return JSMN_ERROR_INVAL;
            }
            token = &tokens[tokenParser->toknext - 1];
            for (;;)
            {
                if (token->start != -1 && token->end == -1)
                {
                    if (token->type != type)
                    {
                        return JSMN_ERROR_INVAL;
                    }
                    token->end = tokenParser->pos + 1;
                    tokenParser->toksuper = token->parent;
                    break;
                }
                if (token->parent == -1)
                {
                    if (token->type != type || tokenParser->toksuper == -1)
                    {
                        return JSMN_ERROR_INVAL;
                    }
                    break;
                }
                token = &tokens[token->parent];
            }
#else
            for (i = tokenParser->toknext - 1; i >= 0; i--)
            {
                token = &tokens[i];
                if (token->start != -1 && token->end == -1)
                {
                    if (token->type != type)
                    {
                        // print_error("JSMN_ERROR_INVAL");
                        return JSMN_ERROR_INVAL;
                    }
                    tokenParser->toksuper = -1;
                    token->end = tokenParser->pos + 1;
                    break;
                }
            }
            /* Error if unmatched closing bracket */
            if (i == -1)
            {
                // print_error("JSMN_ERROR_INVAL");
                return JSMN_ERROR_INVAL;
            }

            for (; i >= 0; i--)
            {
                token = &tokens[i];
                if (token->start != -1 && token->end == -1)
                {
                    tokenParser->toksuper = i;
                    break;
                }
            }
#endif
            break;
        case '\"':
            r = jsmn_parse_string(tokenParser, js, len, tokens, num_tokens);
            if (r < 0)
                return r;
            count++;
            if (tokenParser->toksuper != -1 && tokens != NULL)
                tokens[tokenParser->toksuper].size++;
            break;
        case '\t':
        case '\r':
        case '\n':
        case ' ':
            break;
        case ':':
            tokenParser->toksuper = tokenParser->toknext - 1;
            break;
        case ',':
            if (tokens != NULL && tokenParser->toksuper != -1 &&
                tokens[tokenParser->toksuper].type != JSMN_ARRAY &&
                tokens[tokenParser->toksuper].type != JSMN_OBJECT)
            {
#ifdef JSMN_PARENT_LINKS
                tokenParser->toksuper = tokens[tokenParser->toksuper].parent;
#else
                for (i = tokenParser->toknext - 1; i >= 0; i--)
                {
                    if (tokens[i].type == JSMN_ARRAY || tokens[i].type == JSMN_OBJECT)
                    {
                        if (tokens[i].start != -1 && tokens[i].end == -1)
                        {
                            tokenParser->toksuper = i;
                            break;
                        }
                    }
                }
#endif
            }
            break;
#ifdef JSMN_STRICT
            /* In strict mode primitives are: numbers and booleans */
        case '-':
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case 't':
        case 'f':
        case 'n':
            /* And they must not be keys of the object */
            if (tokens != NULL && tokenParser->toksuper != -1)
            {
                jsmntok_t *t = &tokens[tokenParser->toksuper];
                if (t->type == JSMN_OBJECT ||
                    (t->type == JSMN_STR && t->size != 0))
                {
                    return JSMN_ERROR_INVAL;
                }
            }
#else
            /* In non-strict mode every unquoted value is a primitive */
        default:
#endif
            r = jsmn_parse_primitive(tokenParser, js, len, tokens, num_tokens);
            if (r < 0)
                return r;
            count++;
            if (tokenParser->toksuper != -1 && tokens != NULL)
                tokens[tokenParser->toksuper].size++;
            break;

#ifdef JSMN_STRICT
            /* Unexpected char in strict mode */
        default:
            return JSMN_ERROR_INVAL;
#endif
        }
    }

    if (tokens != NULL)
    {
        for (i = tokenParser->toknext - 1; i >= 0; i--)
        {
            /* Unmatched opened object or array */
            if (tokens[i].start != -1 && tokens[i].end == -1)
            {
                // print_error("JSMN_ERROR_PART");
                return JSMN_ERROR_PART;
            }
        }
    }

    return count;
}

#define MAX_ALLOC_TOKEN 100

bool JSON_processString(const char *pJsonStr, const tagStructure_st tags[], uint8_t maxKeys_u8, uint8_t clearvalueFlag_u8)
{
    int r;
    uint16_t i, j;
    jsmn_parser_t tokenParser;
    jsmntok_t token[MAX_ALLOC_TOKEN];

    memset(token, 0, sizeof(jsmntok_t) * MAX_ALLOC_TOKEN);

    jsmn_init(&tokenParser);
    r = jsmn_parse_tokens(&tokenParser, pJsonStr, strlen(pJsonStr), token, sizeof(token) / sizeof(token[0]));

    if (r < 0)
    {
        // PRINTF("\n[%s]failed:pJsonStr:%s \t r:%d", __func__, pJsonStr, r);
        // print_error("falied: jsmn_parse_tokens :%d", r);
        return FALSE;
    }

    /* Assume the top-level element is an object */
    if ((r < 1) || (token[0].type != JSMN_OBJECT))
    {
        // PRINTF("\n[%s]failed:pJsonStr:%s \t r:%d token[0].type:%d", __func__, pJsonStr, r, token[0].type);
        // print_error("failed: jsmn_parse_tokens:%d", r);
        return FALSE;
    }

    if (clearvalueFlag_u8 == TRUE)
    {
        for (i = 0; i < maxKeys_u8; i++)
        {
            j = 0;
            while (j < 3) //(tags[i].pValueStr[j])
            {
                tags[i].pValueStr[j++] = 0;
            }

            // memset(tags[i].pValueStr, 0, strlen(tags[i].pValueStr));
        }
    }

    /* Loop over all keys of the root object */
    for (i = 1; i < r; i++)
    {
        for (j = 0; j < maxKeys_u8; j++)
        {
            if (equate(pJsonStr, &token[i], tags[j].keyStr) == 0)
            {
                uint16_t len = token[i + 1].end - token[i + 1].start;
                memcpy(tags[j].pValueStr, pJsonStr + token[i + 1].start, len);
                //   PRINTF("pValueStr:%s  keyStr:%s\n", tags[j].pValueStr, tags[j].keyStr);

                tags[j].pValueStr[len] = 0;
                i++;
            }
        }
    }

    return TRUE;
}

uint8_t JSON_extractKeyValuePair(const char *pJsonStr, tagKeyValuePair_st tags[], uint8_t maxKeys_u8)
{
    int r;
    uint16_t i, j;
    jsmn_parser_t tokenParser;
    jsmntok_t token[MAX_ALLOC_TOKEN];

    memset(token, 0, sizeof(jsmntok_t) * MAX_ALLOC_TOKEN);

    jsmn_init(&tokenParser);
    r = jsmn_parse_tokens(&tokenParser, pJsonStr, strlen(pJsonStr), token, sizeof(token) / sizeof(token[0]));

    if (r < 0)
    {
        // PRINTF("\n[%s]failed:pJsonStr:%s \t r:%d", __func__, pJsonStr, r);
        //        print_error("falied: jsmn_parse_tokens :%d", r);
        return FALSE;
    }

    /* Assume the top-level element is an object */
    if ((r < 1) || (token[0].type != JSMN_OBJECT))
    {
        // PRINTF("\n[%s]failed:pJsonStr:%s \t r:%d token[0].type:%d", __func__, pJsonStr, r, token[0].type);
        //        print_error("failed: jsmn_parse_tokens:%d", r);
        return FALSE;
    }

    for (i = 0; i < maxKeys_u8; i++)
    {
        j = 0;
        while (j < 3) //(tags[i].pValueStr[j])
        {
            tags[i].keyStr[j] = 0;
            tags[i].pValueStr[j] = 0;      
            j++;
        }

        // memset(tags[i].pValueStr, 0, strlen(tags[i].pValueStr));
    }

    /* Loop over all keys of the root object */
    j = 0;
    for (i = 1; i < r; i++)
    {
        if (token[i].type == JSMN_STR)
        {
            uint16_t len;
            len = (token[i].end - token[i].start);
            memcpy(tags[j].keyStr, pJsonStr + token[i].start, len);
            tags[j].keyStr[len] = 0;
            
            len = token[i + 1].end - token[i + 1].start;
            memcpy(tags[j].pValueStr, pJsonStr + token[i + 1].start, len);
            //   PRINTF("pValueStr:%s  keyStr:%s\n", tags[j].pValueStr, tags[j].keyStr);

            
            tags[j].pValueStr[len] = 0;
            j++;
            if (j >= maxKeys_u8)
            {
                break;
            }

            i++;
        }
    }

    return j;
}

uint8_t JSON_processArrayObjs(char *pJsonStr, jsonArray_st *jsnArrPtr)
{
    bool start = FALSE;
    uint16_t startAddress = 0, endAddress = 0, i = 0;
    jsnArrPtr->numOfJosnObjs_u8 = 0;

    for (i = 0; pJsonStr[i]; i++)
    {
        if (pJsonStr[i] == '{')
        {
            startAddress = i;
            start = TRUE;
        }
        else if (pJsonStr[i] == '}')
        {
            if (start)
            {
                endAddress = i + 1;
                start = FALSE;
                strncpy(jsnArrPtr->jsonObjs[jsnArrPtr->numOfJosnObjs_u8], pJsonStr + startAddress, endAddress - startAddress);
                jsnArrPtr->numOfJosnObjs_u8++;
            }
        }
    }

    return jsnArrPtr->numOfJosnObjs_u8;
}
