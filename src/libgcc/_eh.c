/* Support routines for exception handling: terminate and the exception context.
   Adapted from GCC 2.95.3 (gcc/libgcc2.c and gcc/eh-common.h), GPL-2.0-or-later with the libgcc exception.
   Copyright (C) 1989, 92-98, 1999 Free Software Foundation, Inc.

   GNU CC is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as
   published by the Free Software Foundation; either version 2, or (at your option) any later version. As a special
   exception, linking this library with other files compiled with GCC does not by itself cause the resulting executable to
   be covered by the GNU General Public License. */

extern void abort (void);
extern void *memset (void *, int, unsigned int);

struct eh_context
{
  void *handler_label;
  void **dynamic_handler_chain;
  /* This is language dependent part of the eh context. */
  void *info;
  /* This is used to remember where we threw for re-throws */
  void *table_index;  /* address of exception table entry to rethrow from */
};

extern void __default_terminate (void) __attribute__ ((__noreturn__));

void
__default_terminate ()
{
  abort ();
}

void (*__terminate_func)() = __default_terminate;

void
__terminate ()
{
  (*__terminate_func)();
}

/* Pointer to function to return EH context. */

static struct eh_context *eh_context_initialize ();
static struct eh_context *eh_context_static ();

static struct eh_context *(*get_eh_context) () = &eh_context_initialize;

#if 0 // not in retail
void *
__throw_type_match (void *catch_type, void *throw_type, void *obj)
{
 if (strcmp ((const char *)catch_type, (const char *)throw_type) == 0)
   return obj;
 return 0;
}

void
__empty ()
{
}

/* Routine to get EH context.
   This one will simply call the function pointer. */

void *
__get_eh_context ()
{
  return (void *) (*get_eh_context) ();
}

/* Get and set the language specific info pointer. */

void **
__get_eh_info ()
{
  struct eh_context *eh = (*get_eh_context) ();
  return &eh->info;
}
#endif

/* Initialize EH context.
   This will be called only once, since we change GET_EH_CONTEXT
   pointer to another routine. */

static struct eh_context *
eh_context_initialize ()
{
  /* Use static version of EH context. */
  get_eh_context = &eh_context_static;

  return (*get_eh_context) ();
}

/* Return a static EH context. */

static struct eh_context *
eh_context_static ()
{
  static struct eh_context eh;
  static int initialized;
  static void *top_elt[2];

  if (! initialized)
    {
      initialized = 1;
      memset (&eh, 0, sizeof eh);
      eh.dynamic_handler_chain = top_elt;
    }
  return &eh;
}
