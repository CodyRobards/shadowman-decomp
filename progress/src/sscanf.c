extern void sscanf_inner(int, int, void *);
/**
 * Variadic front end for sscanf_inner: takes the input text and format string plus output arguments,
 * points firstOutputArg at the first output argument, and hands all three to the core parser, which
 * stores each conversion through that list. The core's assigned-count return value is discarded here;
 * parse_text_entries is the caller.
 */
void sscanf(int inputText, int formatString, ...) {
int *__repair_home1 = &formatString;

    char *firstOutputArg;
    firstOutputArg = (char *)__builtin_next_arg((*__repair_home1));
    sscanf_inner(inputText, (*__repair_home1), &firstOutputArg);
    firstOutputArg = 0;
}

