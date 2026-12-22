#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <assert.h>

#include <sys/param.h>

// returns the length of the token and sets buf to be a string containing the token
// does not modify src
// accepts multiple single-char delimiters in the form of a string (make sure its null terminated)
int get_token(char* src, char* buf, size_t buflen, const char* delims, char* delim_match_once_char) {
    size_t srclen = strlen(src);
    size_t delimcnt = strlen(delims);

    int in_span = 0;
    size_t span_start = 0;
    size_t span_end = 0;

    if (delim_match_once_char != NULL) {
        // initialize to some sentinel value to signify no match yet
        *delim_match_once_char = '\0';
    }

    for (size_t i = 0; i < srclen; i++) {
        char curr = src[i];

        int matched_delimiter = 0;

        for (size_t j = 0; j < delimcnt + 1; j++) {
            char delim = j == delimcnt ? '\0' : delims[j];
            // printf("testing %lc\n", delim);

            if (curr == delim) {
                if (delim_match_once_char != NULL) {
                    if (*delim_match_once_char != '\0') {
                        // matched more than one delimiter, end here.
                        assert(!in_span);

                        // ensure we give an empty token in this case
                        buf[0] = '\0';

                        return i;
                    }

                    // if we requested to match once, return the delimiter that was matched
                    *delim_match_once_char = delim;
                }

                matched_delimiter = 1;
                break;
            } 
        }

        if (!in_span && !matched_delimiter) {
            // begin span
            in_span = 1;
            span_start = i;
        } else if (in_span && matched_delimiter) {
            // end span
            break;
        }

        span_end++;
    }
    
    if (in_span && span_start != span_end) {
        // we found a span, write into buf and return
        size_t span_len = span_end - span_start;

        strncpy(buf, src + span_start, MIN(buflen, span_len));
        buf[span_len] = '\0';

        // equivalent to span_end, but the intent here is to advance the entire length of characters
        // parsed, even if they were not part of the span
        return span_start + span_len;
    }

    return 0;
}

int main(int argc, char** argv) {
    printf("Cash ~ C Awesome SHell\n");
    
    char buf[256] = {0};
    char* bufptr = buf;

    while (1) {
        bufptr = fgets(buf, sizeof(buf), stdin);

        if (bufptr == NULL) {
            printf("Error when parsing line\n");
            break;
        }

        // since the input is terminated by a newline, trim that out
        buf[strlen(buf) - 1] = '\0';

        // shell exit builtin
        if (strcmp(bufptr, "exit") == 0) break;

        size_t cmd_offset = 0;
        while (1) {
            char cmd[32];
            char delim;
            size_t advance = get_token(buf + cmd_offset, cmd, sizeof(cmd), "&>|<", &delim);

            if (advance == 0) break;
            cmd_offset += advance;

            printf("command: %s, delimited by %c (advanced by %lu, total offset is %lu)\n", cmd, delim, advance, cmd_offset);

            // char tok[32];
            // size_t advance = get_token(buf + offset, tok, sizeof(tok), " \n", NULL);

            // if (advance == 0) break;
            // offset += advance;
            
            // printf("advanced: %lu; total offset: %lu\n", advance, offset);
            // printf("%s\n", tok);
        }

        // printf("end line\n");

        // bufptr = buf; // reset it to point to the start
    }

    return 0;
}