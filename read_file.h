#include <stdio.h>
#include <math.h>

#include "poni/poni.h"
#include "poni/poni_glue.h"

static inline
PS_FUN()
ps_strbuf*
read_file(PONI_ABI(ps_strbuf *path)) {
    ps_strbuf *buf = ps_strbuf_new(ctx, 8);
    FILE *file = fopen(path->buffer->contents, "r");

    // Empty string. No error handling. :)
    if(!file) {
        return buf;
    }

    for(;;) {
        int next = fgetc(file);
        if(next == EOF) { break; }

        ps_strfmt_char(ctx, buf, (char)next);
    }

    fclose(file);
    return buf;
}

static inline
PS_FUN("chars_to_str")
ps_strbuf*
ps_chars_to_str(PONI_ABI(PS_DYN_ARRAY(ps_int) array)) PS_DONT_DEFINE {
    struct ps_dynarray_header *h = array;

    struct {
        struct ps_array_header header;
        ps_int contents[];
    } *inner = h->buffer;

    ps_strbuf *buf = ps_strbuf_new(ctx, h->length);
    for(ps_int i = 0; i < h->length; i += 1) {
        ps_strfmt_char(ctx, buf, (char)inner->contents[i]);
    }

    return buf;
}

/// Returns whether the given character is an ASCII digit ['0'..'9'].
static inline
PS_FUN("is_digit")
ps_bool
ps_is_digit(PONI_ABI(ps_int character)) {
    return character >= '0' && character <= '9';
}

/// Reads an integer from the file at the given index. Returns
/// (parsed value, new value of index).
static inline
PS_FUN()
ps_vec2i
read_int(PONI_ABI(ps_strbuf *str, ps_int idx)) {
    ps_int value = 0;
    while(idx < str->length && ps_is_digit(ctx, str->buffer->contents[idx], NULL)) {
        value *= 10;
        value += str->buffer->contents[idx] - '0';
        idx += 1;
    }

    return ps_mk_vec2i(value, idx);
}

static inline
PS_FUN("round")
ps_int
ps_round(PONI_ABI(ps_float x)) {
    return (ps_int)round(x);
}

static inline
PS_FUN("sqrt")
ps_float
ps_sqrt(PONI_ABI(ps_float x)) {
    return sqrt(x);
}