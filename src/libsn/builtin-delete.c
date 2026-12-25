// Written for this project (GPL-3.0) from the retail data; the file name follows emoose/re4 (src/lib/builtin-delete.c, CC0-1.0).
// SN Systems' operators new and delete for programs that define none. They print a warning. The game has its own, so that the
// linker dropped the functions; their messages stayed, after the string of bad_alloc::what() in <new>.

#define LIBRARY_WARNING(name) \
	"\n*** Library warning ***\nYou must define an operator " name "\nsee Pro-DG documentation\n"

const char bad_alloc_what[] = "bad_alloc";
const char new_warning[] = LIBRARY_WARNING("new");
const char vec_new_warning[] = LIBRARY_WARNING("new[]");
const char delete_warning[] = LIBRARY_WARNING("delete");
const char vec_delete_warning[] = LIBRARY_WARNING("delete[]");
