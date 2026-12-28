#include "maclaurin.h"
#include "metamacros.h"
#include <math.h>
#include <stdio.h>

#define PI 3.14159265358979323846

/*  
Expands into the appropriate arguments for ErrorTag
Prepends mcl_ to function name, then regular name, then string
Don't use CAT(), as string literals cannot be token pasted.
*/
#define MCL(func) CAT(mcl_, func), func, STR(func)

typedef double (*dfptr)(double);

typedef struct {
    dfptr approximation;
    dfptr reference;
    const char *name;
} ErrorTag;

int main(void) {
    const ErrorTag funcs[] = {
        {MCL(exp)},
        {MCL(log)},
        {MCL(sin)},
        {MCL(cos)},
        {MCL(tan)},
        {MCL(asin)},
        {MCL(acos)},
        {MCL(atan)},
        {MCL(cosh)},
        {MCL(tanh)},
        {MCL(asinh)},
        {MCL(atanh)},
    };
    const double arg = PI / 4;

    // elements in array of functions to test
    const size_t funcs_len = sizeof(funcs) / sizeof(funcs[0]);

    // iterate over functions and approximations to find error
    for (size_t i = 0; i < funcs_len; ++i) {
        double error = funcs[i].approximation(arg) -
                       funcs[i].reference(arg);
        printf("%s error: %.17g\n", funcs[i].name, error);
    }

    return 0; // TODO: maybe this should fail sometimes?
}