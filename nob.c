// This is your build script. You only need to "bootstrap" it once with `cc -o
// nob nob.c` (you can call the executable whatever actually) or `cl nob.c` on
// MSVC. After that every time you run the `nob` executable if it detects that
// you modifed nob.c it will rebuild itself automatically thanks to
// NOB_GO_REBUILD_URSELF (see below)

// nob.h is an stb-style library
// https://github.com/nothings/stb/blob/master/docs/stb_howto.txt What that
// means is that it's a single file that acts both like .c and .h files, but by
// default when you include it, it acts only as .h. To make it include
// implementations of the functions you must define NOB_IMPLEMENTATION macro.
// This is done to give you full control over where the implementations go.
#define NOB_IMPLEMENTATION

// Always keep a copy of nob.h in your repo. One of my main pet peeves with
// build systems like CMake and Autotools is that the codebases that use them
// naturally rot. That is if you do not actively update your build scripts, they
// may not work with the latest version of the build tools. Here we basically
// include the entirety of the source code of the tool along with the code base.
// It will never get outdated (unless you got no standard compliant C compiler
// lying around, but at that point why are you trying to build a C project?)
//
// (In these examples we actually symlinking nob.h, but this is to keep nob.h-s
// synced among all the examples)
#include "nob.h"
#include <ctype.h>

// Some folder paths that we use throughout the build process.
#define BUILD_FOLDER "build/"
#define SRC_FOLDER "src/"
#define LIBS "./libs/"
#define CLIBS LIBS"clibs/"

void print_usage(const char *program_name)
{
    nob_log(NOB_INFO, "Usage:");
    nob_log(NOB_INFO, "  %s                           - Build and run day_6 2018 (default)", program_name);
    nob_log(NOB_INFO,
            "  %s new-day <year> <day>      - Create new day template in folder "
            "structure",
            program_name);
    nob_log(NOB_INFO, "  %s solve <year> <day> [file] - Build and run specific day", program_name);
    nob_log(NOB_INFO, "");
    nob_log(NOB_INFO, "Examples:");
    nob_log(NOB_INFO,
            "  %s new-day 2018 7            - Create src/2018/day07/ with "
            "solution.c, input.txt, example.txt",
            program_name);
    nob_log(NOB_INFO,
            "  %s solve 2018 7              - Build and run 2018 day 7 (uses "
            "day07/input.txt if available)",
            program_name);
    nob_log(NOB_INFO,
            "  %s solve 2018 7 custom.txt   - Build and run 2018 day 7 with "
            "specific input file",
            program_name);
    nob_log(NOB_INFO,
            "  %s build 2018 7 - build game with debug information",
            program_name);
}

bool create_new_day(int year, int day)
{
    char year_str[16];
    char day_str[16];
    char day_folder[32];
    char year_dir[256];
    char day_dir[512];
    char file_path[512];

    snprintf(year_str, sizeof(year_str), "%d", year);
    snprintf(day_str, sizeof(day_str), "day_%d", day);
    snprintf(day_folder, sizeof(day_folder), "day%02d", day);
    snprintf(year_dir, sizeof(year_dir), SRC_FOLDER "%s", year_str);
    snprintf(day_dir, sizeof(day_dir), "%s/%s", year_dir, day_folder);

    // Create year directory if it doesn't exist
    if (!nob_mkdir_if_not_exists(year_dir))
    {
        return false;
    }

    // Create day directory
    if (!nob_mkdir_if_not_exists(day_dir))
    {
        return false;
    }

    snprintf(file_path, sizeof(file_path), "%s/solution.c", day_dir);

    // Check if file already exists
    if (nob_file_exists(file_path))
    {
        nob_log(NOB_ERROR, "Day %d for year %d already exists at %s!", day, year, day_dir);
        return false;
    }

    // Read template and create new file
    Nob_String_Builder template_content = {0};

    if (!nob_read_entire_file("src/template.c", &template_content))
    {
        nob_log(NOB_ERROR, "Could not read template file. Make sure src/template.c exists.");
        return false;
    }

    // Replace placeholders in template
    Nob_String_Builder final_content = {0};
    const char *template_str = template_content.items;
    const char *current = template_str;
    const char *placeholder;

    while ((placeholder = strstr(current, "{{DAY}}")) != NULL)
    {
        // Add text before placeholder
        nob_sb_append_buf(&final_content, current, placeholder - current);
        // Add day string
        nob_sb_append_cstr(&final_content, day_str);
        current = placeholder + 7; // Length of "{{DAY}}"
    }

    // Add remaining text
    nob_sb_append_cstr(&final_content, current);
    nob_sb_append_null(&final_content);

    if (!nob_write_entire_file(file_path, final_content.items, final_content.count - 1))
    {
        nob_log(NOB_ERROR, "Could not write to %s", file_path);
        nob_sb_free(template_content);
        nob_sb_free(final_content);
        return false;
    }

    nob_sb_free(template_content);
    nob_sb_free(final_content);

    // Create input files inside the day directory
    char input_file[512];
    char example_file[512];
    char readme_file[512];
    snprintf(input_file, sizeof(input_file), "%s/input.txt", day_dir);
    snprintf(example_file, sizeof(example_file), "%s/example.txt", day_dir);
    snprintf(readme_file, sizeof(readme_file), "%s/README.md", day_dir);

    // Create empty input files
    if (!nob_write_entire_file(input_file, "", 0))
    {
        nob_log(NOB_WARNING, "Could not create input file %s", input_file);
    }

    if (!nob_write_entire_file(example_file, "", 0))
    {
        nob_log(NOB_WARNING, "Could not create example file %s", example_file);
    }

    // Create README file
    Nob_String_Builder readme_content = {0};
    nob_sb_append_cstr(&readme_content, "# Day ");
    nob_sb_append_cstr(&readme_content, day_folder);
    nob_sb_append_cstr(&readme_content, ": [Title]\n\n");
    nob_sb_append_cstr(&readme_content, "## Part 1\n\n[Description of part 1]\n\n");
    nob_sb_append_cstr(&readme_content, "## Part 2\n\n[Description of part 2]\n\n");
    nob_sb_append_cstr(&readme_content, "## Notes\n\n- [Any optimization notes or algorithm explanations]\n");
    nob_sb_append_null(&readme_content);

    if (!nob_write_entire_file(readme_file, readme_content.items, readme_content.count - 1))
    {
        nob_log(NOB_WARNING, "Could not create README file %s", readme_file);
    }

    nob_sb_free(readme_content);

    nob_log(NOB_INFO, "✅ Created new day structure for %d/%s", year, day_folder);
    nob_log(NOB_INFO, "📁 Day directory: %s", day_dir);
    nob_log(NOB_INFO, "� Source file: %s", file_path);
    nob_log(NOB_INFO, "� Input file: %s", input_file);
    nob_log(NOB_INFO, "🧪 Example file: %s", example_file);
    nob_log(NOB_INFO, "📖 README file: %s", readme_file);

    return true;
}

bool build(int year, int day)
{
    char year_str[16];
    char day_str[16];
    char day_folder[32];
    char build_dir[256];
    char src_file[512];
    char old_src_file[512];
    char exe_file[512];

    snprintf(year_str, sizeof(year_str), "%d", year);
    snprintf(day_str, sizeof(day_str), "day_%d", day);
    snprintf(day_folder, sizeof(day_folder), "day%02d", day);
    snprintf(build_dir, sizeof(build_dir), BUILD_FOLDER "%s/", year_str);
    snprintf(src_file, sizeof(src_file), SRC_FOLDER "%s/%s/solution.c", year_str, day_folder);
    snprintf(old_src_file, sizeof(old_src_file), SRC_FOLDER "%s/%s.c", year_str, day_str);
#ifdef _WIN32
    snprintf(exe_file, sizeof(exe_file), "%s%s.exe", build_dir, day_str);
#else
    snprintf(exe_file, sizeof(exe_file), "%s%s", build_dir, day_str);
#endif

    // Check if new structure exists, if not check old structure
    if (nob_file_exists(src_file))
    {
        // use_old_structure = false;
    }
    else if (nob_file_exists(old_src_file))
    {
        // use_old_structure = true;
        strcpy(src_file, old_src_file);
    }
    else
    {
        nob_log(NOB_ERROR, "Source file not found. Tried:");
        nob_log(NOB_ERROR, "  New structure: %s", src_file);
        nob_log(NOB_ERROR, "  Old structure: %s", old_src_file);
        nob_log(NOB_ERROR, "Use 'new-day %d %d' to create it.", year, day);
        return false;
    }

    // Create build directory
    if (!nob_mkdir_if_not_exists(BUILD_FOLDER))
        return false;
    if (!nob_mkdir_if_not_exists(build_dir))
        return false;

    Nob_Cmd cmd = {0};

    // Build command
    nob_cmd_append(&cmd, "clang");
    nob_cc_flags(&cmd);
    nob_cmd_append(&cmd, "-std=gnu89");
    nob_cmd_append(&cmd, "-pthread");
    nob_cmd_append(&cmd, "-g");
    nob_cmd_append(&cmd, "-Wpedantic");
    // nob_cmd_append(&cmd, "-I" LIBS);
    nob_cmd_append(&cmd, "-I" CLIBS);

    // Add GSL flags for specific days that need it
    // TODO: add an equivalent include path for windows
    if (day == 24 && year == 2023)
    {
        nob_cmd_append(&cmd, "-lgsl", "-lgslcblas", "-lm");
        nob_cmd_append(&cmd, "-I/usr/local/Cellar/gsl/2.8/include");
        nob_cmd_append(&cmd, "-I/opt/homebrew/Cellar/gsl/2.8/include");
        nob_cmd_append(&cmd, "-L/usr/local/Cellar/gsl/2.8/lib");
        nob_cmd_append(&cmd, "-L/opt/homebrew/Cellar/gsl/2.8/lib");
    }

    nob_cc_output(&cmd, exe_file);
    nob_cc_inputs(&cmd, src_file);

    if (!nob_cmd_run_sync_and_reset(&cmd))
    {
        return false;
    }

    return true;
}

static bool solve_input_changed(const char *exe_file, const char *path)
{
#ifdef _WIN32
    return nob_needs_rebuild1(exe_file, path) != 0;
#else
    // Keep subsecond timestamps so rapid edits can trigger a rebuild too.
    struct stat input, output;
    if (stat(path, &input) < 0 || stat(exe_file, &output) < 0) return true;
#ifdef __APPLE__
    const struct timespec a = input.st_mtimespec, b = output.st_mtimespec;
#else
    const struct timespec a = input.st_mtim, b = output.st_mtim;
#endif
    return a.tv_sec > b.tv_sec || (a.tv_sec == b.tv_sec && a.tv_nsec > b.tv_nsec);
#endif
}

static bool solve_needs_rebuild(const char *exe_file, const char *dep_file,
                                const char *src_file)
{
    if (!nob_file_exists(dep_file)) return true;
    if (solve_input_changed(exe_file, "nob.c") || solve_input_changed(exe_file, "nob.h")) return true;

    // Clang writes a Make rule with a fixed target and the source among its prerequisites.
    Nob_String_Builder deps = {0};
    bool rebuild = true;
    if (!nob_read_entire_file(dep_file, &deps)) goto done;
    nob_sb_append_null(&deps);
    if (strncmp(deps.items, "solve:", 6) != 0) goto done;

    bool found_source = false;
    char *p = deps.items + 6;
    while (*p)
    {
        if (isspace((unsigned char)*p)) { ++p; continue; }
        if (p[0] == '\\' && p[1] == '\n') { p += 2; continue; }
        if (p[0] == '\\' && p[1] == '\r' && p[2] == '\n') { p += 3; continue; }

        char *path = p;
        char *out = p;
        while (*p && !isspace((unsigned char)*p))
        {
            if (p[0] == '\\' && (p[1] == '\n' || (p[1] == '\r' && p[2] == '\n'))) break;
            if (p[0] == '\\' && (p[1] == ' ' || p[1] == '\t' || p[1] == '#')) ++p;
            if (p[0] == '$' && p[1] == '$') ++p;
            *out++ = *p++;
        }
        // Advance before terminating the token in place.
        if (*p == '\\') p += p[1] == '\r' && p[2] == '\n' ? 3 : 2;
        else if (*p) ++p;
        *out = '\0';

        if (solve_input_changed(exe_file, path)) goto done;
        if (strcmp(path, src_file) == 0) found_source = true;
    }
    rebuild = !found_source;

done:
    nob_sb_free(deps);
    return rebuild;
}

bool build_and_run_day(int year, int day, const char *input_file)
{
    char year_str[16];
    char day_str[16];
    char day_folder[32];
    char build_dir[256];
    char src_file[512];
    char old_src_file[512];
    char exe_file[512];
    char dep_file[sizeof exe_file + sizeof ".d"];
    char default_input[512];
    char old_input[512];
    // bool use_old_structure = false;

    snprintf(year_str, sizeof(year_str), "%d", year);
    snprintf(day_str, sizeof(day_str), "day_%d", day);
    snprintf(day_folder, sizeof(day_folder), "day%02d", day);
    snprintf(build_dir, sizeof(build_dir), BUILD_FOLDER "%s/", year_str);
    snprintf(src_file, sizeof(src_file), SRC_FOLDER "%s/%s/solution.c", year_str, day_folder);
    snprintf(old_src_file, sizeof(old_src_file), SRC_FOLDER "%s/%s.c", year_str, day_str);
#ifdef _WIN32
    snprintf(exe_file, sizeof(exe_file), "%s%s.solve.exe", build_dir, day_str);
#else
    snprintf(exe_file, sizeof(exe_file), "%s%s.solve", build_dir, day_str);
#endif
    snprintf(dep_file, sizeof(dep_file), "%s.d", exe_file);
    snprintf(default_input, sizeof(default_input), SRC_FOLDER "%s/%s/input.txt", year_str, day_folder);
    snprintf(old_input, sizeof(old_input), "%s_day_%d.txt", year_str, day);

    // Check if new structure exists, if not check old structure
    if (nob_file_exists(src_file))
    {
        // use_old_structure = false;
    }
    else if (nob_file_exists(old_src_file))
    {
        // use_old_structure = true;
        strcpy(src_file, old_src_file);
        strcpy(default_input, old_input);
    }
    else
    {
        nob_log(NOB_ERROR, "Source file not found. Tried:");
        nob_log(NOB_ERROR, "  New structure: %s", src_file);
        nob_log(NOB_ERROR, "  Old structure: %s", old_src_file);
        nob_log(NOB_ERROR, "Use 'new-day %d %d' to create it.", year, day);
        return false;
    }

    // Create build directory
    if (!nob_mkdir_if_not_exists(BUILD_FOLDER))
        return false;
    if (!nob_mkdir_if_not_exists(build_dir))
        return false;

    Nob_Cmd cmd = {0};

    if (solve_needs_rebuild(exe_file, dep_file, src_file))
    {
        nob_cmd_append(&cmd, "clang");
        nob_cc_flags(&cmd);
        nob_cmd_append(&cmd, "-std=gnu89", "-pthread", "-Wpedantic", "-O3", "-I" CLIBS);
        nob_cmd_append(&cmd, "-MMD", "-MF", dep_file, "-MT", "solve");

        // Add GSL flags for specific days that need it
        // TODO: add an equivalent include path for windows
        if (day == 24 && year == 2023)
        {
            nob_cmd_append(&cmd, "-lgsl", "-lgslcblas", "-lm");
            nob_cmd_append(&cmd, "-I/usr/local/Cellar/gsl/2.8/include");
            nob_cmd_append(&cmd, "-I/opt/homebrew/Cellar/gsl/2.8/include");
            nob_cmd_append(&cmd, "-L/usr/local/Cellar/gsl/2.8/lib");
            nob_cmd_append(&cmd, "-L/opt/homebrew/Cellar/gsl/2.8/lib");
        }

        nob_cc_output(&cmd, exe_file);
        nob_cc_inputs(&cmd, src_file);

        if (!nob_cmd_run_sync_and_reset(&cmd))
        {
            if (nob_file_exists(dep_file)) nob_delete_file(dep_file);
            nob_cmd_free(cmd);
            return false;
        }
    }

    // Run the executable
    nob_cmd_append(&cmd, exe_file);

    // Determine which input file to use
    if (input_file)
    {
        nob_cmd_append(&cmd, input_file);
    }
    else if (nob_file_exists(default_input))
    {
        nob_cmd_append(&cmd, default_input);
    }
    /* If no input file is specified and default doesn't exist, run without
     * arguments */

    bool success = nob_cmd_run_sync_and_reset(&cmd);
    nob_cmd_free(cmd);
    return success;
}

int main(int argc, char **argv)
{
    // This line enables the self-rebuilding. It detects when nob.c is updated and
    // auto rebuilds it then runs it again.
    NOB_GO_REBUILD_URSELF(argc, argv);

    if (argc < 2)
    {
        // Default behavior - build and run 2018 day 6
        return build_and_run_day(2018, 6, NULL) ? 0 : 1;
    }

    const char *command = argv[1];

    if (strcmp(command, "new-day") == 0)
    {
        if (argc < 4)
        {
            nob_log(NOB_ERROR, "Usage: %s new-day <year> <day>", argv[0]);
            return 1;
        }

        int year = atoi(argv[2]);
        int day = atoi(argv[3]);

        if (year < 2015 || year > 2030)
        {
            nob_log(NOB_ERROR, "Year must be between 2015 and 2030");
            return 1;
        }

        if (day < 1 || day > 25)
        {
            nob_log(NOB_ERROR, "Day must be between 1 and 25");
            return 1;
        }

        return create_new_day(year, day) ? 0 : 1;
    }
    else if (strcmp(command, "solve") == 0)
    {
        if (argc < 4)
        {
            nob_log(NOB_ERROR, "Usage: %s solve <year> <day> [input_file]", argv[0]);
            return 1;
        }

        int year = atoi(argv[2]);
        int day = atoi(argv[3]);
        const char *input_file = argc > 4 ? argv[4] : NULL;

        if (year < 2015 || year > 2030)
        {
            nob_log(NOB_ERROR, "Year must be between 2015 and 2030");
            return 1;
        }

        if (day < 1 || day > 25)
        {
            nob_log(NOB_ERROR, "Day must be between 1 and 25");
            return 1;
        }

        return build_and_run_day(year, day, input_file) ? 0 : 1;
    } 
    else if (strcmp (command, "build") == 0)
    {
        if (argc < 4)
        {
            nob_log(NOB_ERROR, "Usage: %s build <year> <day>", argv[0]);
            return 1;
        }

        int year = atoi(argv[2]);
        int day = atoi(argv[3]);
        const char *input_file = argc > 4 ? argv[4] : NULL;

        if (year < 2015 || year > 2030)
        {
            nob_log(NOB_ERROR, "Year must be between 2015 and 2030");
            return 1;
        }

        if (day < 1 || day > 25)
        {
            nob_log(NOB_ERROR, "Day must be between 1 and 25");
            return 1;
        }

        return build(year, day) ? 0 : 1;
    }
    else
    {
        print_usage(argv[0]);
        return 1;
    }
}
