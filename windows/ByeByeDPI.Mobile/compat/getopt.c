#include "getopt.h"

#include <string.h>

char *optarg;
int optind = 1;
int opterr = 1;
int optopt;

static int short_offset;

static int find_short_option(const char *options, int option)
{
    const char *found = strchr(options, option);
    if (!found || option == ':' || (found != options && found[-1] == ':')) {
        return -1;
    }
    return found[1] == ':' ? found[2] == ':' ? optional_argument : required_argument : no_argument;
}

int getopt_long(int argc, char *const argv[], const char *short_options,
        const struct option *long_options, int *long_index)
{
    optarg = NULL;
    if (optind <= 0) {
        optind = 1;
        short_offset = 0;
    }
    if (optind >= argc || !argv[optind] || argv[optind][0] != '-' ||
            argv[optind][1] == '\0') {
        return -1;
    }

    if (short_offset == 0 && argv[optind][1] == '-') {
        const char *name = argv[optind] + 2;
        const char *value = strchr(name, '=');
        size_t name_length = value ? (size_t)(value - name) : strlen(name);
        if (name_length == 0) {
            optind++;
            return -1;
        }
        for (int i = 0; long_options && long_options[i].name; i++) {
            if (strlen(long_options[i].name) != name_length ||
                    strncmp(name, long_options[i].name, name_length) != 0) {
                continue;
            }
            if (long_index) {
                *long_index = i;
            }
            if (long_options[i].has_arg == no_argument) {
                if (value) {
                    optopt = long_options[i].val;
                    optind++;
                    return '?';
                }
            } else if (value) {
                optarg = (char *)value + 1;
            } else if (long_options[i].has_arg == required_argument) {
                if (optind + 1 >= argc) {
                    optopt = long_options[i].val;
                    optind++;
                    return '?';
                }
                optarg = argv[++optind];
            }
            optind++;
            if (long_options[i].flag) {
                *long_options[i].flag = long_options[i].val;
                return 0;
            }
            return long_options[i].val;
        }
        optind++;
        return '?';
    }

    char *arg = argv[optind];
    int option = (unsigned char)arg[1 + short_offset];
    if (!option) {
        optind++;
        short_offset = 0;
        return -1;
    }
    int argument_mode = find_short_option(short_options, option);
    if (argument_mode < 0) {
        optopt = option;
        if (!arg[2 + short_offset]) {
            optind++;
            short_offset = 0;
        } else {
            short_offset++;
        }
        return '?';
    }
    if (argument_mode != no_argument) {
        const char *inline_arg = arg + 2 + short_offset;
        if (*inline_arg) {
            optarg = (char *)inline_arg;
            optind++;
            short_offset = 0;
        } else if (argument_mode == required_argument) {
            if (optind + 1 >= argc) {
                optopt = option;
                optind++;
                short_offset = 0;
                return '?';
            }
            optarg = argv[optind + 1];
            optind += 2;
            short_offset = 0;
        } else {
            optind++;
            short_offset = 0;
        }
    } else if (!arg[2 + short_offset]) {
        optind++;
        short_offset = 0;
    } else {
        short_offset++;
    }
    return option;
}
