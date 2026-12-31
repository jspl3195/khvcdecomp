/* text_table.cpp - TextTable */
#include "kh_mod.hpp"

/* ==== 0x0010BE14  (file offset 0x0BE14)  text_table_create =========================================== */
/* GUESS: names. The text table's constructor (KHApp.texts, made by kh_OnAppStart): allocates its 8 bytes
   when `table` is 0 (returns 0 when out of memory), keeps the app and loads the game's texts from
   "language.m3g" (m3g_load_last_object, the Swerve Loader, JSR-184 1.1, Loader.load: its last object is
   kept as the source the texts are looked up in). Verified against the binary under emulation (unicorn,
   callees stubbed): 3,000 cases with the others of its round, the same. */
TextTable::TextTable()   /* 8 bytes */
{
  app = (KHApp *)(*g_pHelperFuncs->GetAppInstance)();
  source = app->context->m3gLoadLastObject(STRING_LANGUAGE_DOT_M3G);
}

/* ==== 0x0010CDA4  (file offset 0x0CDA4)  text_table_destroy ========================================== */
/* GUESS: names. The text table's destructor (kh_OnAppStop): releases the texts' source (the object loaded
   from "language.m3g") and frees the table when `freeIt` is set (the binary's tail jump to helper_free at
   0x0010cdd0). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases with
   the others of its round, the same. */
TextTable::~TextTable()
{
  if (source != (ISwerveObject *)0x0)
    source->Release();
}

/* ==== 0x0011421C  (file offset 0x1421C)  text_table_get_text ========================================= */
/* GUESS: names. The narrow text with the id `textId` from the text table, as a new string in *text
   (user_parameter_get_text, from the table's source; the binary's tail jump at 0x00114238). Returns
   user_parameter_get_text's result, or, without a source, r0 as the binary leaves it: the table. Verified
   against the binary under emulation (unicorn, callees stubbed): 299 cases, the same. */
int32 TextTable::getText(int32 textId, char **text)
{
  if (source == 0)
    return (int32)this;
  return app->context->userParameterGetText((ISwerveObject *)source, textId, (char **)text);
}

/* ==== 0x00114774  (file offset 0x14774)  text_table_get_wide_text ==================================== */
/* GUESS: names. The text with the id `textId` from the text table, as a new wide string in *text (left as
   it is when there is none): the narrow text (user_parameter_get_text, from the table's source) turned
   into a wide one (string_to_wide) and freed. Verified against the binary under emulation (unicorn,
   callees stubbed): 301 cases, the same. */
void TextTable::getWideText(int32 textId, AECHAR **text)
{
  char *narrow;

  if (source == 0)
    return;
  narrow = (char *)0x0;
  app->context->userParameterGetText((ISwerveObject *)source, textId, (char **)&narrow);
  if (narrow != (char *)0x0) {
    app->context->stringToWide(&narrow, text);
                    /* helper[27] void free(void *p)  (AEEHelperFuncs +0x6c, via *(base-4)) */
    (*g_pHelperFuncs->free)(narrow);
  }
}

