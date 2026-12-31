/*
 * kh_types.h - kh.mod's own data structures.
 *
 * Needs brew_types.h and swv_types.h first (Ghidra: list brew_types.h, swv_types.h, then this file
 * in Parse C Source).
 * No includes or macros, so Ghidra's C parser accepts it.
 *
 * Field names are mine unless they come from the BREW SDK. Every one carries the evidence it
 * rests on: the function that writes it, or the call it is passed to. "GUESS:" marks a meaning
 * that the evidence suggests but does not prove. Unknown fields are named field_<offset>.
 * Addresses are emulator addresses (Ghidra image base 0x00100000).
 */

#ifndef KH_TYPES_H
#define KH_TYPES_H

/* ---- Swerve 3D engine -----------------------------------------------------------------------
 * ISwerve, IGraphics3D, SwerveGlobals and the class-id enum live in swv_types.h (shared with the
 * swv21brew.mod program). ISwerveTarget is the name kh_mod.c uses for the Graphics3D interface
 * that kh_OnAppStart gets from ISwerve::CreateObject(SWV_GRAPHICS3D) and binds to the screen.
 */
typedef struct IGraphics3D ISwerveTarget;   /* struct tag: valid even if swv_types.h is parsed later */

/* Generic interface pointer for objects whose class is not identified yet. */
typedef struct IBaseVtbl { uint32 (*AddRef)(void *po); uint32 (*Release)(void *po); } IBaseVtbl;
typedef struct IBase { const IBaseVtbl *pvt; } IBase;

/* ---- KHApp: the applet object (AEEApplet_New(0xE0, ...) in AEEClsCreateInstance) -----------
 * 0xE0 bytes. Offsets +0x00..+0x1F are AEEApplet. Constructor/destructor pairs named below are
 * the functions that create the object in kh_OnAppStart and destroy it in kh_OnAppStop.
 */
typedef struct KHApp {
    AEEApplet      a;                /* +0x00 BREW applet header (SDK) */
    struct SwerveGlobals *pSwerveGlobals; /* +0x20 owned by swv21brew: swv_NewSwerve (0x01039df4) allocates the
                                        engine's globals and stores them here (GetAppInstance()+0x20) */
    AEEDeviceInfo  devInfo;          /* +0x24 ISHELL_GetDeviceInfo target (kh_OnAppStart) */
    struct ISwerve *pSwerve;         /* +0x64 ISHELL_CreateInstance(AEECLSID_SWERVE); released in kh_OnAppStop */
    ISwerveTarget *pSwerveTarget;    /* +0x68 Graphics3D: pSwerve->CreateObject(SWV_GRAPHICS3D, &...);
                                        released in kh_OnAppStop */
    ISwerveObject *pObj6c;           /* +0x6c the scene's World (GUESS; its calls are World slots: Find,
                                        Get/SetActiveCamera, Get/SetBackground; animations_drop_missing
                                        looks the animations' user ids up in it); released in kh_OnAppStop;
                                        framebuffer binding is skipped when it is NULL */
    IDIB          *pScreenDIB;       /* +0x70 device bitmap QueryInterface(AEECLSID_DIB) */
    AEERect        rcView;           /* +0x74 {0, 0, devInfo.cxScreen, devInfo.cyScreen} */
    uint32         lastFrameTime;    /* +0x7c GUESS: names; aee_GetUpTimeMS at the previous frame
                                        (app_update) */
    uint32         frameTime;        /* +0x80 aee_GetUpTimeMS at this frame */
    uint32         gameTime;         /* +0x84 GUESS: the sum of the frames' elapsed times */
    uint32         elapsed;          /* +0x88 ms since the previous frame, at most 200 (hud_draw, the
                                        game's update) */
    int32          field_8c;         /* +0x8c set to 0x1e or a computed value at the end of kh_OnAppStart */
    int32          nErr;             /* +0x90 GUESS: start-up error code; every init step is skipped
                                        once it is non-zero, and key releases are ignored */
    struct AppContext *context;      /* +0x94 GUESS: name; the object most functions take first
                                        (app_context_create, app_context_destroy) */
    struct TextTable *texts;         /* +0x98 the game's texts (text_table_create, text_table_destroy) */
    struct Animations *animations;   /* +0x9c the scene's animations; created by animations_create,
                                        destroyed by animations_destroy */
    struct Intro  *intro;            /* +0xa0 the opening sequence (intro_create), destroyed by
                                        intro_destroy */
    void          *pGame;            /* +0xa4 GUESS: game state; receives key releases (kh_OnKeyRelease);
                                        destroyed by 0x10c2c4 */
    struct Progress *progress;       /* +0xa8 the player's progress (munny, experience, level, controls);
                                        created by 0x10b4e4; EVT_APP_MESSAGE handled only while set */
    uint32         field_ac;         /* +0xac GUESS: meaning; aee_GetUpTimeMS when app_tick last turned the
                                        backlight on (every 250 ms) */
    uint32         dwStartTimeMS;    /* +0xb0 aee_GetTimeMS() at EVT_APP_START */
    uint32         bStarted;         /* +0xb4 GUESS: set to 1 at EVT_APP_START; the settings loader
                                        (settings_load) counts a launch (Progress launchCount) and
                                        clears it */
    uint32         bSuspended;       /* +0xb8 GUESS: set to 1 at EVT_APP_SUSPEND */
    struct SoundSet *effects;        /* +0xbc GUESS: name; the game's 13 sound effects (game_create): 0
                                        sora_jump, 1 sora_hit, 2 enemy_hit, 3 sora_swipe, 4 bad, 5 good, 6
                                        keyblade, 7 explode, 8 water, 9 thud, 10 transition, 11
                                        magic_alert, 12 magic_cast (sound_set_play) */
    struct SoundSet *levelSounds;    /* +0xc0 GUESS: name; the level's sounds (the script's loadSounds) */
    char          *pBufc4;           /* +0xc4 a heap string (string_replace; freed in kh_OnAppStop): the
                                        level's name ("training", a progress record's name) */
    char          *pBufc8;           /* +0xc8 a heap string (string_replace; freed in kh_OnAppStop): the
                                        script summary's level name, copied to pBufc4 */
    uint32         field_cc;         /* +0xcc the request the next tick carries out (app_tick): 1 the
                                        opening, 2 a new game, 3 the next level, 4 a save, 7 a saved game,
                                        0xd quit, 0xe - 0x10 "Loading" first; 5 paused (app_pause) */
    struct ScreenStack *screens;     /* +0xd0 the open screens (menus); created by screen_stack_create(0,
                                        pMe), destroyed by screen_stack_destroy.
                                        screen_stack_handle_event handles its events */
    struct Hud    *hud;              /* +0xd4 the in-game HUD (hud_create); cleared when its screen is
                                        closed (screen_stack_close_top) */
    uint32         fpStatus;         /* +0xd8 GUESS: soft-float status word (what a compiler fplib keeps in a
                                        static). Address returned by kh_GetFpStatusPtr; read by
                                        kh.mod's double->float at 0x12479c (tests bit 0x800). */
    int32          errnoValue;       /* +0xdc the C library's errno (set_errno, kh_GetErrnoPtr); GUESS: kept here as
                                        BREW modules have no writable statics */
} KHApp;

/* ---- The app's context (GUESS: names) ----------------------------------------------------------------
 * KHApp.context (app_context_create, 0x14 bytes): passed first to most of the game's functions
 * (string_split, string_to_float, the scene loaders, ...), which mostly do not read it. */
/* ---- A sound set (GUESS: names) -----------------------------------------------------------------------
 * Sounds played through BREW IMedia (sound_set_create, 0x34 bytes): one entry per file, its media class
 * from the file's extension (.mp3, .mid; .qcp is renamed and played as .pmd). KHApp keeps the game's
 * effects and the level's sounds in two; the app context and the music players keep others. */
typedef struct SoundEntry {
    IMedia  *media;               /* +0x00 */
    int32    looping;             /* +0x04 GUESS: name; set by sound_set_loop, which registers
                                     sound_entry_on_notify to play it again each time it ends; 0 at
                                     creation and after sound_set_stop */
    int32    volume;              /* +0x08 the MM_PARM_VOLUME it plays at: the set's when started; 50 at
                                     creation */
} SoundEntry;                     /* 0x0c bytes */

typedef struct SoundSet {
    struct KHApp *app;            /* +0x00 GetAppInstance() at creation */
    SoundEntry **entries;         /* +0x04 `count` entries */
    void   **data;                /* +0x08 with sound_set_create's last argument set: each file's
                                     contents (sound_set_load_file), played from memory (MMD_BUFFER), or 0
                                     where the load failed (played from the file); 0 otherwise */
    int32    count;               /* +0x0c */
    uint8    unknown_10[0x1c];
    int32    current;             /* +0x2c the sound last started (sound_set_play); -1 at creation and
                                     after sound_set_stop */
    int32    volume;              /* +0x30 the sounds' volume (sound_set_set_volume); 50 at creation */
} SoundSet;                       /* 0x34 bytes */

typedef struct AppContext {
    int32    music;                 /* +0x00 GUESS: name; the music playing, MUSIC_*
                                     (app_context_set_music, app_context_stop_music); MUSIC_NONE at
                                     creation */
    struct SoundSet *sounds[2];      /* +0x04 two sound sets (sound_set_create's kind, destroyed by
                                     sound_set_destroy); the Options screen sets their volume
                                     (sound_set_set_volume, Progress +0x598) */
    struct KHApp *app;            /* +0x0c */
    ISwerveObject *transform;     /* +0x10 a Swerve Transform (ISwerve::CreateObject) */
} AppContext;                     /* 0x14 bytes */

/* ---- A web request (GUESS: names) ------------------------------------------------------------------
 * The game's HTTP client for its server, http://swervenet.superscape.com/ (web_request_create, 0x5c
 * bytes): downloads (disney/download.php, web_request_download) and rankings (disney/rank.php and
 * rankex.php). The response is read through `callback` (web_request_read), the reply parsed by
 * web_request_parse_reply, and the listener told what happened (web_request_notify). */
typedef void (*WebRequestListener)(int32 context,int32 event,int32 value,int32 detail,int32 extra);
typedef struct WebRequest {
    WebRequestListener listener;  /* +0x00 told about progress, replies and failures
                                     (screen_stack_on_web_event) */
    AEECallback callback;         /* +0x04 the IWeb's callback: pfnNotify = web_request_read */
    IWebResp *response;           /* +0x20 the response being read */
    int32    received;              /* +0x24 bytes received so far (the resume position) */
    char    *data;                  /* +0x28 the data received */
    int32    dataSize;              /* +0x2c the size of data */
    int32    started;               /* +0x30 set once the first part of the response was read */
    int32    retries;               /* +0x34 retries so far (web_request_retry); -1 after the last */
    char    *url;                   /* +0x38 the URL of the request */
    char    *baseUrl;               /* +0x3c a download's URL without its position */
    uint32   readCount;             /* +0x40 reads so far; progress is reported every 20 */
    int32    context;               /* +0x44 passed to the listener (the screen stack) */
    int32    state;                 /* +0x48 0 new, 1 idle, 3 downloading, 4 rankex, or the rank state */
    KHApp   *app;                   /* +0x4c */
    IFileMgr *fileMgr;            /* +0x50 created by web_request_download */
    IWeb    *web;                   /* +0x54 */
    IShell  *shell;                 /* +0x58 the app's (the retry timer) */
} WebRequest;                     /* 0x5c bytes */

/* ---- Lists (GUESS: names) ----------------------------------------------------------------------
 * The children of a menu or UI element (for example the list at menu +0x24), kept as two parallel
 * arrays. list_get_entry reads an entry by position (0 when out of range); list_find_entry returns the
 * entry whose id matches; list_set_entry adds or replaces one; list_remove_entry takes one out. The key map of a UIElement (+0x60) is searched the same way. */
typedef struct UIList {
    int32    count;                 /* +0x00 number of entries */
    int32   *ids;                   /* +0x04 one id per entry (the key pickers have ids 400-406) */
    int32   *entries;               /* +0x08 the entries, usually UIElement pointers */
    int32    capacity;              /* +0x0c room in both arrays */
    int32    growBy;                /* +0x10 how much list_set_entry grows them by when they are full */
} UIList;

/* ---- The screen stack (GUESS: names) -------------------------------------------------------------
 * The game's open screens (menus), KHApp.screens. Each screen has its position as its id in the list
 * (0 = the bottom); the top one, id depth - 1, is the one shown (screen_stack_top). Screens have a
 * vtable at +0 whose slots hold self-relative offsets: slot 0 destroys the screen, +0x20 resumes it
 * when it becomes the top again (screen_stack_close_top). */
typedef struct ScreenStack {
    struct KHApp *app;            /* +0x00 */
    struct KHApp *applet;         /* +0x04 GUESS: name; the app as well: the constructor's second argument,
                                     stored first (+0x00 later); read for its IShell and IDisplay */
    struct TextTable *texts;      /* +0x08 the app's text table (KHApp.texts; screen_stack_get_text) */
    IDisplay *display;            /* +0x0c passed to the elements' draw methods (ui_element_draw); GUESS: the
                                     IDisplay */
    IGraphics *graphics;          /* +0x10 what the elements draw with (ui_element_draw, graphics_set_color) */
    AEERect *rect;                /* +0x14 GUESS: name; the display's rectangle: every screen's size
                                     (screen_create) */
    struct WebRequest *webRequest; /* +0x18 the current ranking or download request: the menu handler
                                     (screen_stack_handle_event) destroys the previous one and creates it, with
                                     screen_stack_on_web_event as its listener; 0 at creation, destroyed by
                                     screen_stack_destroy */
    IImage *frameImages[6];       /* +0x1c the corners of the framed text boxes (text_box_draw): left and
                                     right for style 1, 3 and 2 */
    UIList *screens;              /* +0x34 the open screens, by position */
    int32    depth;                 /* +0x38 how many screens are open */
    struct KeyOption *keyOptions; /* +0x3c GUESS: name; the Controls screen's ring of key options
                                     (key_picker_setup), freed when the screen closes */
    UIList  *keyTexts;              /* +0x40 the key glyphs "0" - "9", "*", "#" (wide), by the ids -1000 -
                                     -1011 (screen_stack_create; screen_stack_get_text) */
    struct UIElement *keyPickers[7]; /* +0x44 GUESS: name; the Controls screen's key pickers (ids 400 -
                                     406), one per Progress.controls[] entry (screen_stack_all_keys_bound) */
    int32    field_60;              /* +0x60 0 when screen_stack_handle_event starts a download for event
                                     100, else 1; the web reply handler (screen_stack_on_web_event) reads
                                     it */
    char    *savedLevelName;        /* +0x64 GUESS: name; a copy of KHApp.pBufc4 made (string_replace)
                                     before pBufc8 replaces it for a download; 0 at creation */
} ScreenStack;                    /* 0x68 bytes (screen_stack_create); only the fields named so far */

/* ---- The text table (GUESS: names) -------------------------------------------------------------------
 * KHApp.texts (text_table_create, 8 bytes): the game's texts by id, read from `source`
 * (user_parameter_get_text: its vtable +0x30 copies the text with an id), narrow (text_table_get_text) or
 * wide (text_table_get_wide_text). */
typedef struct TextTable {
    struct KHApp *app;            /* +0x00 */
    ISwerveObject *source;        /* +0x04 the last object of "language.m3g" (m3g_load_last_object),
                                     released by text_table_destroy */
} TextTable;

/* ---- The game's UI elements (GUESS: names) ------------------------------------------------------
 * A UIElement is a screen, menu entry or widget, created by menu_item_create with its type in +0x34.
 * Elements form a tree: each has an id and a parent, and keeps its children in a UIList
 * (ui_element_add_child / ui_element_find_child). Only the fields used by the functions named so far
 * are named; the rest is padding.
 * Type 8 is the key picker of the Controls screen; +0x3c..+0x48 and +0x68 are its own fields. */
typedef struct KeyOption {
    struct KeyOption *previous;   /* +0x00 */
    struct KeyOption *next;       /* +0x04 */
    int32    label;                 /* +0x08 the text shown for it: 0x1484CCBF "undefined", -1000..-1011
                                     the keys 0..9, *, # (GUESS: glyph ids) */
    int32    keyCode;               /* +0x0C AVK_UNDEFINED, AVK_0..AVK_9, AVK_STAR or AVK_POUND */
} KeyOption;                      /* 0x10 bytes; the Controls screen links 13 of them in a ring */

/* The UI classes' vtable: VTABLE_0010165C (the game screen), VTABLE_001016A0 (TextBox), VTABLE_001016C0
 * (TextLine), VTABLE_001016E0, VTABLE_00101700 (the plain screen) and VTABLE_00101724 (the base
 * UIElement), in kh_mod.h (GUESS: names). In kh.mod each entry is the method's offset from the table;
 * every method takes the object first (`self`, an element of the table's class). */
typedef struct UIElementVtbl {
    void   (*destroy)(void *self);                                       /* +0x00 slot 0 */
    void   (*update)(void *self,int32 now,int32 elapsed);                 /* +0x04 slot 1 */
    int32  (*handleKey)(void *self,int32 eventCode,int32 keyCode,int32 keyParameter); /* +0x08 slot 2 */
    void   (*drawOverChildren)(void *self,IDisplay *display,IGraphics *graphics); /* +0x0c slot 3 */
    void   (*draw)(void *self,IDisplay *display,IGraphics *graphics);     /* +0x10 slot 4 */
    uint32 (*getPrimaryColor)(void *self);                                /* +0x14 slot 5 */
    uint32 (*getSecondaryColor)(void *self);                              /* +0x18 slot 6 */
    uint32 (*getBorderColor)(void *self);                                 /* +0x1c slot 7 */
    void   (*resume)(void *self); /* +0x20 slot 8: the screens' only (VTABLE_0010165C, 00101700) */
} UIElementVtbl;

typedef struct UIElement {
    const UIElementVtbl *vtable;  /* +0x00 its class's vtable (VTABLE_00101724 for a plain element) */
    uint8  visible;               /* +0x04 drawn only when set (ui_element_draw); 1 from
                                     ui_element_create */
    uint8  unknown_05[0x03];
    AEERect *rect;                /* +0x08 its rectangle (allocated by ui_element_create) */
    int32    id;                    /* +0x0c its id among its parent's children (ui_element_add_child) */
    uint32 primaryColor;          /* +0x10 set by ui_element_handle_key for each type and state; -1: the
                                     parent's (ui_element_get_primary_color) */
    uint32 secondaryColor;        /* +0x14 the fill of its background; -1: the parent's
                                     (ui_element_get_secondary_color) */
    uint32 borderColor;           /* +0x18 the outline of its background; -1: the parent's
                                     (ui_element_get_border_color) */
    uint8  hasBackground;         /* +0x1c ui_element_draw paints its rectangle (secondary fill, border
                                     outline) */
    uint8  unknown_1d[0x03];
    int32   *owner;                 /* +0x20 the menu (screen) it belongs to; screen_stack_handle_event
                                       handles its events */
    UIList *children;             /* +0x24 its children, by id (ui_element_find_child) */
    int32    nextAutomaticId;       /* +0x28 counts down from 0: the ids -1, -2, ... given to children
                                     added without an id (or with one already in use) */
    struct UIElement *parent;     /* +0x2c the element it was added to */
    struct TextLine *label;        /* +0x30 the text element that shows its caption or current value
                                     (menu_item_create, menu_add_buttons) */
    int32    type;                  /* +0x34 MENU_ITEM_* (kh_mod.h): 2..0xc; 8 = key picker */
    int32    selectEvent;           /* +0x38 the event sent to the owner when SELECT is pressed */
    KeyOption *options;           /* +0x3c key picker: the ring of options */
    KeyOption *selectedOption;    /* +0x40 key picker: the option shown */
    int32   *setting;               /* +0x44 key picker: the setting it edits (a key code) */
    int32    index;                 /* +0x48 key picker: its row (0..6), passed to key_picker_unbind_duplicates on UP / DOWN */
    uint8  enabled;               /* +0x4c GUESS: meaning; a key picker with 0 is drawn all white */
    uint8  unknown_4d[0x03];
    ITextCtl *listener;           /* +0x50 a BREW control (GUESS: an ITextCtl, class 0x01003009) that
                                     gets the keys the element does not handle itself */
    int32    progressValue;         /* +0x54 the download progress bar (type 0xb): how far it is; 0 at
                                     creation; drawn as width * value / maximum
                                     (menu_item_draw_over_children) */
    int32    progressMaximum;       /* +0x58 the progress bar's maximum; 0 at creation */
    uint32 flags;                 /* +0x5c bit 1: it has the focus (ui_element_set_focus), so it keeps its
                                     highlight colours (ui_element_handle_key) */
    UIList *keyMap;               /* +0x60 searched with the key code by list_find_entry */
    struct Screen *screen;        /* +0x64 the screen it has (or last had) the focus on
                                     (ui_element_set_focus); its key map moves the focus there */
    int32    originalKeyCode;       /* +0x68 key picker: the setting's value when it was set up */
    IImage  *image;               /* +0x6c picture item (type 0xc): its image (ui_element_load_image),
                                     drawn centred (menu_item_draw), released by menu_item_destroy; the
                                     menu items are 0x70 bytes (menu_item_create) */
} UIElement;


/* ---- Text boxes and text lines (GUESS: names) -------------------------------------------------------
 * A text box (text_box_create, VTABLE_001016A0) shows a wide text wrapped into text lines
 * (text_box_set_text), a page at a time (UP / DOWN scroll it, text_box_handle_key), in the look of its
 * style (text_style_create). A text line (text_line_create, VTABLE_001016C0) is one line of text in a
 * font, placed in its rectangle by its alignment; the menus also use them as labels. Both start with the
 * UI element's 0x30 bytes (ui_element_create): cast to UIElement for those. */
typedef struct TextStyle {
    int32  type;                  /* +0x00 0 a round-cornered box, 1-3 framed (blue, red, orange), 5 scrolls */
    uint32 alignment;             /* +0x04 of its lines (text_line_draw); bit 0x20 lines from the top, 0x10
                                     from the bottom, else centred (text_box_layout); 9 by default */
    int32  horizontalMargin;      /* +0x08 6 (15 framed) */
    int32  verticalMargin;        /* +0x0c 4 (6 framed) */
    int32  lineSpacing;           /* +0x10 0 */
    uint16 font;                  /* +0x14 AEE_FONT_NORMAL (0x8000) */
    uint8  unknown_16[0x02];
    uint32 fillColor;             /* +0x18 the box's secondary colour (its background) */
    uint32 primaryColor;          /* +0x1c the box's primary colour (the text, the outline) */
    uint32 borderColor;           /* +0x20 */
    uint8  autoSize;              /* +0x24 the box takes the height of its text (text_box_set_text) */
    uint8  unknown_25[0x03];
} TextStyle;                      /* 0x28 bytes */

typedef struct TextLine {
    uint8    element[0x30];       /* +0x00 the UI element */
    int32    textWidth;           /* +0x30 the text's width in its font */
    int32    height;              /* +0x34 the font's ascent + descent */
    AECHAR  *text;                /* +0x38 */
    uint16   font;                /* +0x3c AEE_FONT_NORMAL */
    uint8    unknown_3e[0x02];
    uint32   alignment;           /* +0x40 bits 4 left, 2 right, else centred; 0x20 top, 0x10 bottom, else
                                     in the middle */
    int32    textX;               /* +0x44 where text_line_draw last drew it */
    int32    textY;               /* +0x48 */
} TextLine;                       /* 0x4c bytes */

typedef struct TextBox {
    uint8    element[0x30];       /* +0x00 the UI element */
    UIList  *lines;               /* +0x30 its text lines, by position */
    TextStyle *style;             /* +0x34 */
    int32    firstLine;           /* +0x38 the first line shown */
    int32    visibleLines;        /* +0x3c how many fit; -1 until text_box_set_text works it out */
    AEETriangle *tail;           /* +0x40 a speech bubble's tail: its tip and a base on one side
                                     (text_box_set_tail), drawn under a type 0 box; freed with the box */
    uint8    scrollable;          /* +0x44 a type 5 style with more lines than fit: a scroll bar */
    uint8    unknown_45[0x03];
    TextLine *moreLine;           /* +0x48 the "more" mark shown when lines follow (text_box_layout) */
    int32    framed;              /* +0x4c a style of type 1, 2 or 3 */
} TextBox;                        /* 0x50 bytes */

/* ---- A screen (GUESS: names) -------------------------------------------------------------------------
 * A plain screen (screen_create, VTABLE_00101700): a UI element the size of the display, put on the
 * screen stack, with the element that has the focus and up to two soft key entries. Starts with the UI
 * element's 0x30 bytes: cast to UIElement for those (the UIElement struct also carries the menu items'
 * fields from +0x30 on, which a screen does not have). The menus' pages and dialogs are plain screens;
 * the HUD (Hud) builds on one. */
typedef struct Screen {
    uint8    element[0x30];       /* +0x00 the UI element */
    UIElement *focus;             /* +0x30 the element with the focus (ui_element_set_focus sets it) */
    UIElement **softKeys;         /* +0x34 its first and second soft key entries (8 bytes); their selectEvent
                                     is sent when the player's soft key is pressed */
    uint8    framed;              /* +0x38 screen_create's third argument; set: the draw method
                                     screen_draw paints a window frame (COLOR_PURPLE_GREY, then
                                     COLOR_GREY_LILAC, then frameFillColor inside) */
    uint8    unknown_39[0x03];
    int32    kind;                /* +0x3c GUESS: name; SCREEN_* (kh_mod.h): SCREEN_PLAIN from
                                     screen_create, set by the menus and hud_create */
    uint32   frameFillColor;      /* +0x40 GUESS: name; the window's colour (screen_draw),
                                     COLOR_PALE_LAVENDER at creation */
    struct KHApp *app;            /* +0x44 the stack's app */
} Screen;                         /* 0x48 bytes (screen_create) */

/* The in-game HUD screen (KHApp.hud; hud_create, vtable VTABLE_0010165C): a screen element with
 * the player's bars and the level script's texts. Only what hud_show_loading / hud_hide_loading use is
 * named so far; the script code (script_command_run) still reads the rest through offsets. */
typedef struct Hud {
    Screen   screen;              /* +0x00 the plain screen it builds on (screen_create, framed 0) */
    uint8    showMagicPoints;     /* +0x48 GUESS: name; 1 at creation: hud_draw draws the MP as five
                                     pips */
    uint8    showPlayerGauge;     /* +0x49 1 at creation: the player's health gauge (hud_draw_gauge,
                                     right) */
    uint8    showTargetGauge;     /* +0x4a 0 at creation: the target's health gauge (hud_draw_gauge,
                                     left) */
    uint8    unknown_4b;
    int32    targetHealth;        /* +0x4c the target's health (an enemy's or a boss hitsphere's), set when
                                     it is hit */
    int32    targetMaximumHealth; /* +0x50 its gauge is drawn only when above 0 */
    int32    targetLowHealth;     /* +0x54 below it the target's gauge blinks red; Progress.lowHealth at
                                     creation */
    struct TextBox *texts[5];     /* +0x58 GUESS: names; the script's texts by slot (hud_show_text; slot
                                     0 a speech bubble), removed by hud_remove_text */
    int32    scrolling[5];        /* +0x6c set by hud_show_scrolling_text */
    int32    leaving[5];          /* +0x80 GUESS: name; 1 while the text scrolls out (slot 3 when its
                                     messageTime runs out; hud_draw) */
    uint32   scrollSpeeds[5];     /* +0x94 floats (their bits): content height / 500.0 */
    uint32   scrollPositions[5];  /* +0xa8 floats (their bits): the box's top */
    int32    messageTime;         /* +0xbc GUESS: name; ms a status message stays (2000) */
    int32    cinematic;           /* +0xc0 GUESS: name; the script's setScreenMode (hud_set_cinematic): no
                                     gauges while set (hud_draw); the timer tick tests it for 1 */
    uint8    unknown_c4[0x08];
    int32    blinkTime;           /* +0xcc GUESS: name; aee_GetUpTimeMS at creation, +350 at each flip of
                                     blinkOn */
    uint8    keyPressed;          /* +0xd0 GUESS: name; 0 at creation, 1 once its key handler
                                     (hud_handle_key) has run; while 0, its resume method (hud_resume)
                                     ends the status message state (KHApp.field_cc 5) */
    uint8    blinkOn;             /* +0xd1 GUESS: name; 1 at creation, flipped every 350 ms (hud_draw):
                                     a gauge below its low threshold is drawn only while set */
    uint8    unknown_d2[0x02];
    IImage  *playerIcon;          /* +0xd4 kh.bar 5001: a 14x14 silver disc with a white heart, in the
                                     player's gauge */
    IImage  *targetIcon;          /* +0xd8 kh.bar 5002: a 14x14 black disc with yellow eyes (a Heartless),
                                     in the target's gauge */
    UIElement *loadingText;       /* +0xdc GUESS: name; child 900 (text 0x254DA109), hidden until
                                     hud_show_loading */
    uint32   savedColor;          /* +0xe0 the primary colour from before hud_show_loading */
} Hud;                           /* 0xe4 bytes (hud_create) */

/* ---- Level scripts (GUESS: names) ------------------------------------------------------------------
 * The levels and screens are driven by scripts: lines of text, one command each ("AddSoftKey ...",
 * "PlayAnim ...", "If ... / Else / EndIf", "SaveGame", ...), parsed into script commands
 * (script_command_parse) and run by script_command_run. A timed script (a sequence) runs its commands
 * at given times (script_sequence_update). */
typedef struct ScriptCommand {
    int32    type;                  /* +0x00 by the command's name (script_command_parse, script_command_run);
                                     0x4c none */
    struct KHApp *app;            /* +0x04 */
    int32    owner;                 /* +0x08 the object or screen whose script it is (0 for a sequence's);
                                     what a script's "ME" names (script_command_find_object) */
    struct LevelObject *object;   /* +0x0c the object it acts on, by name (script_command_find_object) */
    struct LevelObject *target;   /* +0x10 a second object */
    uint32   value[2];              /* +0x14 floats (their bits): a speed, an angle, an amount, ... */
    int32    number[4];             /* +0x1c integers: a mode, a sound, an animation's user id (a hash),
                                     a colour 0xRRGGBB, a text box's rectangle, ... */
    uint32   hash;                  /* +0x2c a name's hash (string_hash): a text's parameter */
    int32    flag[4];               /* +0x30 options, by command */
    char    *text;                  /* +0x40 a text argument: a name, a condition, a list (freed by
                                     script_command_destroy) */
    uint32   vector[3];             /* +0x44 floats (their bits): a position, an offset, a view */
} ScriptCommand;                  /* 0x50 bytes */

typedef struct ScriptSequence {
    ScriptCommand **commands;     /* +0x00 count commands */
    int32   *times;                 /* +0x04 count + 1 times (ms); the last one ends the sequence */
    int32    count;                 /* +0x08 */
    int32    elapsed;               /* +0x0c ms since the sequence started */
    int32    next;                  /* +0x10 the next command to run */
} ScriptSequence;                 /* 0x14 bytes */

/* ---- The player's progress (GUESS: names) -----------------------------------------------------
 * KHApp.progress. Only the fields used by the functions named so far are named; the rest is padding.
 * progress_add_experience levels up through levels[] (levels 0-8); progress_score = munny + 100 *
 * experience. The Controls key bindings (key_picker_setup) are controls[]. */
typedef struct ProgressLevel {
    int32    experienceNeeded;      /* +0x00 experience at which this level-up happens */
    int32    reward;                /* +0x04 1: maximumHealth + 1.0f, 2: levelRewardTwoCount + 1,
                                     3: levelRewardThreeCount + 1 */
} ProgressLevel;

typedef struct ProgressRecord {
    int32    best;                  /* +0x00 GUESS: a best score; replaced only by a higher one after a level */
    int32    downloaded;            /* +0x04 GUESS: name; the value the ranking sent back for the level
                                     (progress_set_record, from a name~value list); -1 after a level */
} ProgressRecord;                 /* GUESS: names; Progress.records */
typedef struct Progress {
    uint8  statusFlags[100];      /* +0x000 one byte per status text (GUESS: names) */
    char  *statusTexts[100];      /* +0x064 named status texts, for example "Out of magic" while magicPoints is
                                     0; set and cleared by progress_set_status */
    int32    variableValues[100];   /* +0x1f4 GUESS: names; the level script's variables (setVar, incVar, decVar,
                                     ifVar): their values (progress_find_variable, progress_set_variable) */
    char    *variableNames[100];    /* +0x384 and their names; 0 = free slot */
    uint32 health;                /* +0x514 GUESS: a float (its bits); refilled from maximumHealth */
    uint32 maximumHealth;         /* +0x518 GUESS: a float (its bits); +1.0f by a level reward of type 1 */
    uint32 gaugeFullHealth;       /* +0x51c GUESS: name; a float (its bits), 9.0 at the start: the maximum
                                     health that fills the whole gauge (hud_draw_gauge) */
    uint32 lowHealth;             /* +0x520 GUESS: name; a float (its bits), 2.0 at the start: below it the
                                     player's gauge blinks red (hud_draw_gauge) */
    int32    magicPoints;           /* +0x524 MP: progress_add_magic_points, 0..maximumMagicPoints */
    int32    maximumMagicPoints;    /* +0x528 */
    int32    munny;                 /* +0x52c the currency: progress_add_munny; spent in shops */
    int32    levelRewardTwoCount;   /* +0x530 GUESS: meaning (a stat level?); 1 at the start, +1 by a level
                                     reward of type 2 */
    int32    levelRewardThreeCount; /* +0x534 GUESS: meaning (a stat level?); 1 at the start, +1 by a level
                                     reward of type 3 */
    int32    experience;            /* +0x538 progress_add_experience */
    ProgressLevel levels[10];     /* +0x53c the level-ups of levels 0-8 (progress_add_experience), and
                                     levels[9] (+0x584): GUESS, a tenth entry nothing reads - 500 and 0 for
                                     a new game (progress_new_game), its experience also set by the
                                     script's setLevelUp of level 9. Until 2026-11-03 this was levels[9]
                                     followed by field_584 and unknown_588[4]; split them again if a
                                     reader of +0x584 / +0x588 turns up. */
    int32    level;                 /* +0x58c 0-9; no level-ups after 9 */
    char    *userId;                /* +0x590 GUESS: name; the online user id (the web requests'
                                     uid=), set once by progress_set_user_id */
    int32    soundVolume;           /* +0x594 GUESS: name; the sound effects' volume: 40 at creation, the
                                     menu (screen_stack_handle_event) cycles it through 20, 40, 60 and 0;
                                     set on the app's effects (KHApp.effects) with sound_set_set_volume,
                                     and an effect plays (sound_set_play) only while it is above 0; saved
                                     with the settings */
    int32    musicVolume;           /* +0x598 GUESS: name; the music's volume: 40 at creation, cycled the
                                     same way; set with sound_set_set_volume on the context's two sound
                                     sets, a level's and the training's music; saved with the settings */
    int32    spells[3];             /* +0x59c 0 at the start; set for each spell the player has (GUESS: names);
                                     character_on_key casts only those */
    int32    showEnemyHealth;       /* +0x5a8 GUESS: name (a fourth ability after the spells, a "scan"); 1
                                     after a reset (progress_new_game); when set, an enemy that is hit shows
                                     its health in the HUD (enemy_hopper_turn, enemy_turn); saved as '0'/'1'
                                     */
    int32    field_5ac;             /* +0x5ac 0 at the start */
    int32    field_5b0;             /* +0x5b0 0 at the start */
    int32    field_5b4;             /* +0x5b4 0 at the start; GUESS: a count of items that refill half the MP
                                     (the Magic key with no MP, after field_5b8) */
    int32    field_5b8;             /* +0x5b8 0 at the start; GUESS: a count of items that refill all of it */
    AECHAR  *collectablesText;      /* +0x5bc script setCollectables: the collectables' name */
    int32    collectables;          /* +0x5c0 and their number */
    int32    playTime;              /* +0x5c4 GUESS: name; the time played, in seconds: 0 at creation;
                                     progress_add_play_time adds the seconds since app->dwStartTimeMS;
                                     sent as the time (t=) of the ranking and download requests; saved
                                     with the settings */
    int32    launchCount;           /* +0x5c8 GUESS: name; 1 at creation; +1 when the settings are loaded
                                     with app->bStarted set (settings_load, which clears it), so once per
                                     launch; sent as the ranking's u1= value; saved with the settings */
    int32    controls[7];           /* +0x5cc the Controls key bindings (BREW key codes): Forwards, Backwards,
                                     Left, Right, Action, Status, Magic; a text's "#UP", "#DOWN", "#LEFT",
                                     "#RIGHT", "#ACTION", "#INV", "#MAGIC" (text_expand_key_names) */
    int32    softKeys[2];           /* +0x5e8 the keys that act as the left and the right soft key (screen_handle_key):
                                     AVK_SOFT1 and AVK_SOFT2, swapped when the text 0x052F918F exists */
    char    *recordNames[25];       /* +0x5f0 GUESS: names; the saved records' names (a level's, KHApp.pBufc4);
                                     0 or "" when free (progress_find_record, progress_set_record) */
    ProgressRecord records[25];   /* +0x654 their values */
    int32    summaryPending;        /* +0x71c GUESS: name; set when the level's summary (event 0x75) saves
                                     the game, so that after a suspend (app_tick) the summary opens
                                     again; saved as '0'/'1' */
    int32    levelLoaded;           /* +0x720 GUESS: name; 1 once the level file is loaded (game_create),
                                     0 after a reset and a finished download (screen_stack_on_web_event);
                                     saved */
    struct KHApp *app;            /* +0x724 the app it belongs to */
    uint8   *saveCopy;             /* +0x728 GUESS: name; the last saved game, 0x800 bytes (progress_save
                                     copies it there), which the loader progress_load reads with no file
                                     name */
} Progress;                       /* 0x72c bytes (INTEGER_1836, progress_create) */

/* ---- Level objects -------------------------------------------------------------------------------
 * game_create_objects walks the level's scene (Swerve nodes) and makes a level object for every node
 * that has a name (its user parameter 0x009660B3), choosing the class by the node's tags (node_has_tag):
 * "MotionEntity", "CombatRegion", "BossCombatRegion", or a plain LevelObject. All of them start with the
 * LevelObject fields (kind, parent, node, nameId, app at +0x84); the subclasses are written out flat
 * rather than embedding it. Names are hashed by string_hash (strlen, then from the last character
 * hash = hash * 0x19660D + c + 0x3C6EF35F, made positive, & 0x3FFFFFFF); the WORD_HEXADECIMAL_ ids
 * passed around with level data are such hashes. Fields whose meaning is not known are named by offset. */
struct LevelObject;

/* A level object's collision shape (GUESS: names), 0x48 bytes (collision_shape_create), filled by
 * collision_shape_setup from a text: its first word starts with "inner" or "outer" and ends with the
 * form ("circle", "cylinder", "cuboid", "rect", "sphere", "poly"); the next words give the sizes, or
 * "use verts" for the size of the entity's vertices. */
typedef struct CollisionShape {
    int32    kind;                  /* +0x00 1 "inner", 2 "outer" */
    int32    form;                  /* +0x04 3 circle, 4 cylinder, 5 cuboid, 6 rect, 7 sphere, 8 poly */
    uint32 position[3];           /* +0x08 floats (their bits): the entity's position
                                     (node_get_world_position) */
    uint32 minimum[3];            /* +0x14 floats: the box around it */
    uint32 maximum[3];            /* +0x20 floats */
    uint32 radius;                /* +0x2c a float (its bits) */
    uint32 height;                /* +0x30 a float (its bits); level_object_get_height */
    struct KHApp *app;            /* +0x34 GetAppInstance() at creation */
    uint32 *vertices;             /* +0x38 floats, 3 per vertex (a "poly", or the 4 corners of a cuboid or
                                     "rect": minimum x and y, maximum x minimum y, maximum x and y, minimum
                                     x maximum y, counter-clockwise, so `clockwise` stays 0); its edges are
                                     what collision_shape_turn_direction tests */
    int32    vertexCount;           /* +0x3c */
    int32    clockwise;             /* +0x40 a "poly": the entity's "Clockwise" tag */
    ISwerveObject **vertexEntities; /* +0x44 a "poly": the entities named "%dtransform", one per vertex;
                                     released by collision_shape_destroy */
} CollisionShape;                 /* 0x48 bytes */

typedef struct LevelObject {
    uint8  kind;                  /* +0x000 0 LevelObject, 1 MotionEntity, 2 Character (character_create,
                                     0x338 bytes), 3 "Camera" (camera_create, 0x214 bytes), 4 CombatRegion,
                                     5 BossCombatRegion; 2 and 3 are MotionEntity subclasses */
    uint8  unknown_001[0x03];
    struct LevelObject *parent;   /* +0x004 the object of the nearest named node above it, or 0 for the
                                     "NoParent" tag */
    ISwerveObject *node;          /* +0x008 its scene node (AddRef'd) */
    uint32 nameId;                /* +0x00c the hash (string_hash) of its name */
    ISwerveObject *field_10;      /* +0x010 a second node, 0 at creation; its picking follows node's
                                     (level_object_set_picking) */
    char    *clipart;               /* +0x014 GUESS: name; 0 at creation; the name of its clipart (script
                                     loadClipart, or the first word of its node's user data,
                                     level_object_setup), loaded by level_object_load_clipart */
    ISwerveObject *clipartNode;   /* +0x018 GUESS: name; its clipart's scene (level_object_load_clipart),
                                     unloaded by level_object_unload_clipart; 0 at creation */
    int32    clipartLoaded;         /* +0x01c GUESS: name; 0 at creation, 1 once level_object_load_clipart
                                     has loaded its clipartNode; unloadClipart needs it */
    int32    field_20;              /* +0x020 level_object_destroy passes it and field_24 to
                                     level_object_unload_clipart (dropAnimations, destroyChildren) */
    int32    field_24;              /* +0x024 */
    int32    field_28;              /* +0x028 level_object_load_clipart's `duplicate`
                                     (level_object_setup) */
    int32    field_2c;              /* +0x02c level_object_load_clipart's `optional`
                                     (level_object_setup) */
    int32    field_30;              /* +0x030 0 at creation */
    int32    scriptsEnabled;        /* +0x034 GUESS: name; 1 at creation; its trigger runs its onEntry /
                                     onExit scripts only while set (setScriptOn / setScriptOff,
                                     character_lift) */
    int32    field_38;              /* +0x038 1 at creation */
    int32    field_3c;              /* +0x03c 1 at creation */
    int32    field_40;              /* +0x040 0 at creation; while set, level_object_update reads the
                                     position from the scene every update (a moving object) */
    int32    field_44;              /* +0x044 0 at creation; while set, level_object_update aligns its node
                                     to the active camera */
    int32    field_48;              /* +0x048 0 at creation */
    int32    field_4c;              /* +0x04c 0 at creation */
    int32    field_50;              /* +0x050 0 at creation */
    int32    hasTriggerScripts;     /* +0x054 GUESS: name; 0 at creation; set when it has an onEntry or
                                     onExit script (level_object_setup): game_update_objects runs its
                                     trigger */
    int32    playerInside;          /* +0x058 GUESS: name; 0 at creation; the player has entered it
                                     (level_object_update_trigger) */
    int32    visible;               /* +0x05c GUESS: name; its node's rendering flag, as last asked
                                     (level_object_is_visible) */
    int32    needsFacing;           /* +0x060 GUESS: name; 0 at creation; set with facingAngle by its
                                     node's user parameter 0x32CA0CC6 (level_object_setup) */
    uint32   facingAngle;           /* +0x064 a float (its bits), degrees: the player enters only facing it
                                     within +-facingAngle, and leaves when turning beyond it */
    uint32 position[3];           /* +0x068 floats (their bits): x, y, z (level_object_get_position); z is
                                     the bottom (callers add half the height for the middle) */
    uint32   previousPosition[3]; /* +0x074 GUESS: name; floats (their bits): position before the last
                                     update (level_object_update) */
    uint32 radius;                /* +0x080 a float (its bits): the first scene shape's radius, or 0
                                     (level_object_setup) */
    struct KHApp *app;            /* +0x084 GetAppInstance() at creation */
    int32    updateTime;            /* +0x088 GUESS: names; the last update's now and elapsed (ms) */
    int32    updateElapsed;         /* +0x08c */
    CollisionShape *sceneShapes[20]; /* +0x090 the shapes of the nodes of its scene with user parameter
                                     0x019E5BAF (game_add_collision_shapes, through
                                     game_collect_collision_shapes) */
    int32    sceneShapeCount;       /* +0x0e0 0 at creation */
    CollisionShape *shapes[2];    /* +0x0e4 the shapes its node's user parameter 0x2101870D lists */
    int32    shapeCount;            /* +0x0ec 0 at creation */
    struct ScriptCommand **scripts[4]; /* +0x0f0 its event scripts (level_object_run_script), parsed by
                                     level_object_setup from its node's user parameters: onInit, onEntry,
                                     onExit and onUIAction (their string_hash 0x3310A2A1, 0x0B090BAC,
                                     0x08E8548D, 0x19631267); 0 at creation */
    int32    scriptLengths[4];     /* +0x100 their numbers of commands */
} LevelObject;                    /* 0x110 bytes */

/* "MotionEntity" (kind 1): a LevelObject that moves; the base of kinds 2 and 3. */
typedef struct MotionEntity {
    uint8  kind;                  /* +0x000 LevelObject.kind */
    uint8  unknown_001[0x07];     /* the LevelObject fields, where not named */
    ISwerveObject *node;          /* +0x008 LevelObject.node: handed the position (slot +0x4c) and the
                                     heading (slot +0x5c) by motion_entity_turn */
    uint8  unknown_00c[0x5c];
    uint32 position[3];           /* +0x068 LevelObject.position */
    uint8  unknown_074[0x10];
    struct KHApp *app;            /* +0x084 LevelObject.app */
    uint8  unknown_088[0x88];
    uint32  *speeds;              /* +0x110 GUESS: name; floats (their bits) per ms, one per movement mode
                                     (the node's user parameter 0x3488ACED / 1000, motion_entity_setup);
                                     0 at creation */
    uint32  *speedsCopy;          /* +0x114 GUESS: name; the same values, kept apart; only freed */
    uint32   field_118;           /* +0x118 a float (its bits): the node's user parameter 0x1DED5D32 / 1000
                                     (motion_entity_setup) */
    uint32   field_11c;           /* +0x11c the same value */
    uint32   field_120;           /* +0x120 a float (its bits); 0 at creation (character_create); the pitch
                                     motion_entity_setup applies (motion_entity_pitch_by) */
    uint32   field_124;           /* +0x124 a float (its bits); 0 at creation; the heading it applies
                                     (motion_entity_turn) */
    LevelObject *orbitCenter;     /* +0x128 0 at creation; when set, motion_entity_turn moves the entity
                                     around it (the camera around its target) */
    int32    field_12c;             /* +0x12c 0 at creation; an object (LevelObject *) it rides on: each
                                     update it moves by the last step of that object
                                     (motion_entity_update) */
    uint32 pitch;                 /* +0x130 a float (its bits): the up/down angle, in degrees, -180..180
                                     (motion_entity_get_pitch / _set_pitch / _pitch_by) */
    uint32   pitchAxis[3];        /* +0x134 floats (their bits): the pitch's axis, (1, 0, 0)
                                     (motion_entity_setup); pitch and pitchAxis are pitchNode's
                                     orientation (JSR-184 1.1, Transformable.setOrientation) */
    uint32 heading;               /* +0x140 a float (its bits): the direction it faces, in degrees,
                                     -180..180 (motion_entity_get_heading / _turn / _start_turn) */
    uint32   headingAxis[3];      /* +0x144 floats (their bits): the heading's axis, (0, 0, 1)
                                     (motion_entity_setup); the node's orientation */
    int32    moving;                /* +0x150 GUESS: names (motion_entity_move_to, motion_entity_update); 1
                                     while a scripted move runs */
    int32    turning;               /* +0x154 0 at creation; 1 while a turn started by motion_entity_start_turn
                                     runs */
    ISwerveObject *pitchNode;     /* +0x158 GUESS: name; 0 at creation; its node's first child as a
                                     Group (QueryInterface 9, SWV_GROUP; motion_entity_setup),
                                     handed &pitch (SetOrientation, slot +0x5c) whenever the pitch
                                     changes; released by motion_entity_destroy */
    uint32   restTranslation[3];  /* +0x15c floats (their bits): its node's translation at set-up
                                     (motion_entity_setup; Transformable.getTranslation) */
    uint32 moveFrom[3];           /* +0x168 floats (their bits): where the move started */
    uint32 moveTo[3];             /* +0x174 floats (their bits): its target */
    uint32 moveDelta[3];          /* +0x180 floats (their bits): moveTo - moveFrom */
    int32    moveCurves[3];         /* +0x18c per axis: 0 linear, 1 1 - cos, 2 sin */
    uint8  endField38;            /* +0x198 at the end: LevelObject.field_38 (0 or 1; else unchanged) */
    uint8  endScriptsEnabled;     /* +0x199 at the end: LevelObject.scriptsEnabled (the same) */
    uint8  endVisible;            /* +0x19a 0: hidden at the end */
    uint8  unknown_19b[0x01];
    LevelObject *moveScriptObject; /* +0x19c run its script 0x03AD1271 at the end, when set */
    int32    moveTime;              /* +0x1a0 ms into the move; negative during the delay */
    int32    moveDuration;          /* +0x1a4 ms; negative: from the distance and moveSpeed */
    uint32   moveSpeed;             /* +0x1a8 a float (its bits): units per ms */
    int32    moveStarted;           /* +0x1ac set once the delay has passed */
    uint32   bounceHeight;          /* +0x1b0 floats (their bits): a bounce after the move (0 none), */
    uint32   bounceDamping;         /* +0x1b4 its height's factor per bounce, */
    uint32   bounceOffset;          /* +0x1b8 the height left in the current bounce */
    uint32   bounceBase;            /* +0x1bc and the z it bounces from */
    uint32 turnAngle;             /* +0x1c0 a float (its bits): the angle left to turn, positive */
    uint32 turnSpeed;             /* +0x1c4 a float (its bits): the turn speed, its sign the direction */
} MotionEntity;                   /* 0x1c8 bytes */

/* ---- The camera (GUESS: names) -----------------------------------------------------------------------
 * The "Camera" level object (kind 3, camera_create, 0x214 bytes; name hash 0x2E6723BD): a motion entity
 * that follows its target. Only what the level scripts set (script_command_run) is named. */
typedef struct Camera {
    uint8    entity[0x1c8];       /* +0x000 the MotionEntity (its first byte LevelObject.kind, 3) */
    ISwerveObject *field_1c8;     /* +0x1c8 the Swerve Camera (the pitch node's grandchild) that
                                     game_activate_camera makes the World's active camera; 0 at creation,
                                     released by camera_destroy */
    LevelObject *target;          /* +0x1cc the object it follows (the player's character, name hash
                                     0x10C617E4) */
    int32    field_1d0;           /* +0x1d0 setCameraFocus's flag[2] (camera_set_focus) */
    uint32   targetHeading;       /* +0x1d4 a float (its bits), degrees: the target's heading, saved by
                                     camera_update; camera_recenter_yaw turns the yaw behind it */
    uint32   view[3];             /* +0x1d8 floats (their bits): setCameraFocus's named views (STANDARD_VIEW
                                     90, 0, 10; HIGH_VIEW 60, 45, 45; ...) */
    uint32   fixedView;           /* +0x1e4 GUESS: name; when set, camera_update skips the ground pitch
                                     (camera_pitch_over_ground) and the wall check (camera_avoid_walls);
                                     0 at creation, set nowhere else in the listing */
    int32    activeRotation;      /* +0x1e8 setActiveRotOn / setActiveRotOff */
    uint32   focus[3];            /* +0x1ec floats (their bits): a point it looks at (matchPosition) */
    uint32   pitch;               /* +0x1f8 a float (its bits), degrees (GUESS: name): how far above the
                                     focus it sits, z = focus + sin pitch * distance; setXRot's angle;
                                     10.0 from matchPosition; 0 at creation */
    uint32   yaw;                 /* +0x1fc a float (its bits), degrees (GUESS: name): its direction around
                                     the focus, x, y = focus - (cos yaw, sin yaw) * cos pitch * distance
                                     (the update camera_update); setYRot - 90 (camera_set_yaw); 0 at
                                     creation */
    int32    recenterHeld;        /* +0x200 GUESS: name; set while Forwards or Backwards
                                     (Progress.controls[0] / [1]) or AVK_UP / AVK_DOWN is held
                                     (camera_on_key), cleared by
                                     kh_OnKeyRelease; while set and the target moves, camera_update turns
                                     the yaw behind it */
    ISwerveObject *field_204;     /* +0x204 a RayIntersection (class 0x15) made by camera_setup, for
                                     camera_avoid_walls's picks; 0 at creation, released by
                                     camera_destroy */
    uint32   distance;            /* +0x208 a float (its bits; GUESS: name): how far it is from the focus;
                                     3.5 at creation, eased back to 3.5 by the update */
    uint32   groundOffset;        /* +0x20c a float (its bits; GUESS: name): how far above the target's
                                     middle the camera must be to stay 1.5 above the ground under it
                                     (camera_pitch_over_ground); 0 at creation */
    int32    skipCollision;       /* +0x210 GUESS: name; when set, the next update skips the wall check
                                     (camera_avoid_walls) and clears it; set by camera_set_yaw; 0 at
                                     creation */
} Camera;                         /* 0x214 bytes (camera_create) */

/* "Character" (kind 2, 0x338 bytes, character_create; GUESS: names): the player's character, a MotionEntity.
 * It plays its animations on three channels (character_play_animation): channel 0 alone, or channels 2
 * and 3 together (GUESS: two body parts); a request on 2 or 3 stops channel 0, and one on 0 stops 2 and 3. */
typedef struct Character {
    uint8  kind;                  /* +0x000 2 (LevelObject.kind) */
    uint8  unknown_001[0x07];     /* the LevelObject and MotionEntity fields, where not named */
    int32    node;                  /* +0x008 its scene node, an ISwerveObject (LevelObject.node) */
    uint8  unknown_00c[0x40];
    int32    field_4c;              /* +0x04c set to 1 by character_setup */
    uint8  unknown_050[0x30];
    uint32 radius;                /* +0x080 LevelObject.radius */
    struct KHApp *app;            /* +0x084 LevelObject.app */
    int32    field_88;              /* +0x088 GUESS: a time in ms; its seconds pick a random spell */
    uint8  unknown_08c[0x9c];
    LevelObject *orbitCenter;     /* +0x128 MotionEntity.orbitCenter */
    int32    field_12c;             /* +0x12c MotionEntity.field_12c */
    uint8  unknown_130[0x98];
    int32    state;                 /* +0x1c8 0xc at creation; the action key starts an attack in states 4, 5,
                                     6, 0x11 and 0x12, forwards turns 0x11 into 0x13 */
    int32    field_1cc;             /* +0x1cc 10 at creation; 0xb and 8 set by the action key */
    int32    field_1d0;             /* +0x1d0 character_set_state does not enter 0xe while it is 0xe */
    int32    field_1d4;             /* +0x1d4 field_1cc as the last update left it (character_update) */
    int32    controllable;          /* +0x1d8 1 at creation (character_create); the keys move it only while set */
    ISwerveObject *field_1dc;     /* +0x1dc the game scene's object with user id 0x0F846A96 (Find); its
                                     slot +0x48 fills field_1f8 */
    ISwerveObject *field_1e0;     /* +0x1e0 the object with user id 0x0D44B786 */
    ISwerveObject *field_1e4;     /* +0x1e4 the object with user id 0x1DFBEC7F; its slot +0x8c is called
                                     with 0 */
    ISwerveObject *field_1e8;     /* +0x1e8 the object with user id 0x314D49C5 */
    ISwerveObject *field_1ec;     /* +0x1ec the object with user id 0x0A893452 */
    ISwerveObject *shadow;        /* +0x1f0 the scene "CharacterShadow" (app_context_add_object) */
    int32    hasShadow;             /* +0x1f4 1 when shadow was loaded */
    uint32   restTranslation[3];  /* +0x1f8 floats (their bits): field_1dc's translation at setup (slot
                                     +0x48; character_get_root_offset) */
    uint32   climbTop;            /* +0x204 GUESS: names (character_set_state, states 4 - 6); floats (their
                                     bits): the climbed object top z, */
    uint32   climbBase;           /* +0x208 its bottom z + half the height of the character */
    int32    targets[3];            /* +0x20c entities the player's attacks hit: [0] the current target
                                     (boss_combat_region_hit_target), [n] the one of the enemy numbered n;
                                     set by the enemies (enemy_set_target) and boss_combat_region_update */
    uint32 targetPosition[3];     /* +0x218 floats (their bits): targets[0]'s position when an
                                     attack starts (character_attack) */
    int32    field_224;             /* +0x224 set to 1 when the Magic key refills MP with an item */
    int32    field_228;             /* +0x228 7 at creation; the player's state handed to the hit
                                     functions: the attack under way (character_attack: 7 the
                                     keyblade, 0-2 a spell) */
    int32    selectedSpell;         /* +0x22c 0-2, or 8 for a random known one (character_on_key) */
    LevelObject *spellEffect;     /* +0x230 GUESS: name; the effect object of the spell cast last
                                     (character_attack) */
    LevelObject *targetEffects[2]; /* +0x234 GUESS: name; the level objects named by hash 0x2BB0C920 and
                                     0x19DB98DB (game_find_object): spell 2 puts one on each target it hits
                                     (character_update) */
    struct CombatRegion *combatRegion;          /* +0x23c the combat region it is in, or 0 */
    struct BossCombatRegion *bossCombatRegion;  /* +0x240 the boss combat region it is in, or 0 */
    int32    field_244;             /* +0x244 cleared when the action key starts an attack; the tree or ladder
                                     climbed (script setCharacterMode) */
    LevelObject *hangTarget;      /* +0x248 script setCharacterMode HANG's second object */
    LevelObject *carried;         /* +0x24c GUESS: name; the object it carries (character_lift; character_drop
                                     clears it) */
    LevelObject *mirrorObject;    /* +0x250 script setMirror: the object, or 0 */
    uint32 mirrorOffset[3];       /* +0x254 floats (their bits) */
    uint32 mirrorAngle;           /* +0x260 a float (its bits) */
    int32    mirrorFlags[4];        /* +0x264 -X, -Y, -Z, -R */
    int32    swimNoClimb;           /* +0x274 script setCharacterMode SWIM: 1 for SWIM_NO_CLIMB */
    uint8  forwardsHeld;          /* +0x278 the movement keys: 0 up, 1 held (character_on_key, from its */
    uint8  backwardsHeld;         /* +0x279 Controls binding or its arrow key: AVK_UP, AVK_DOWN, AVK_LEFT, */
    uint8  leftHeld;              /* +0x27a AVK_RIGHT, and AVK_SELECT for the action), 2 held since before */
    uint8  rightHeld;             /* +0x27b an interruption (character_freeze_held_keys: ignored until */
    uint8  actionHeld;            /* +0x27c released, character_on_key_release); character_move_by_keys
                                     reads them */
    uint8  unknown_27d[0x03];
    int32    controlDirection;      /* +0x280 -1: the movement keys are reversed (forwards <-> backwards,
                                     left <-> right; character_move_by_keys), else normal; set by the level
                                     script (character_set_control_direction) */
    int32    field_284;             /* +0x284 set to 1 by a script setCombatRegion without a region */
    uint32 field_288;             /* +0x288 a float (its bits); level data 0x1218EC09 */
    uint32 field_28c;             /* +0x28c a float (its bits); level data 0x2073D363 */
    uint32   field_290;             /* +0x290 a float (its bits): the fall left (character_move_by_keys); 0 at creation */
    uint32 field_294;             /* +0x294 a float (its bits): float_divide(level data 0x1932DEDD,
                                     1000.0) */
    int32    field_298;             /* +0x298 when set (or field_29c), a move leaves its state alone
                                     (character_block_move) */
    int32    field_29c;             /* +0x29c landing makes field_1cc 10 when set, 9 when not; when set,
                                     falling off steps it 0.5 aside first (character_fit_move) */
    int32    attackTime;            /* +0x2a0 GUESS: name; 0 at creation; the attack's length in ms
                                     (character_attack) */
    int32    layered;               /* +0x2a4 0 at creation; 1 while channels 2 and 3 are in use */
    int32    field_2a8;             /* +0x2a8 5000 when it enters state 0xc (character_set_state) */
    int32    animation;             /* +0x2ac the animation on channel 0, -1 none */
    int32    channelTwoAnimation;   /* +0x2b0 the animation on channel 2, -1 none */
    int32    channelThreeAnimation; /* +0x2b4 the animation on channel 3, -1 none */
    int32    animations[29];        /* +0x2b8 its animations' indexes, found by user id (character_setup); 9-12
                                     play at speed 2.0, 19, 21 and 27 at 1.5 */
    uint32   lastPosition[3];     /* +0x32c GUESS: name; floats (their bits): its position as the last
                                     update left it (character_update) */
} Character;                      /* 0x338 bytes */

/* KHApp.pGame (GUESS: names): the game state; it holds the level objects. */
typedef struct Game {
    ISwerveObject *root;          /* +0x000 a scene whose level objects game_create creates */
    ISwerveObject *field_04;      /* +0x004 a scene loaded by app_context_add_object; its level objects are created
                                     too */
    ISwerveObject *characterGroup; /* +0x008 the "character_grp" scene, added to root (game_create) */
    ISwerveObject *generalScripts; /* +0x00c the "general_scripts" scene, added to root (game_create) */
    LevelObject *objects[120];    /* +0x010 0 = free slot (game_find_free_object_slot) */
    struct Camera *camera;        /* +0x1f0 the camera */
    ISwerveObject *field_1f4;     /* +0x1f4 the camera's Swerve Camera (Camera.field_1c8), kept by
                                     game_setup */
    struct Character *character;  /* +0x1f8 the player's character (game_create creates it from the scene's
                                     entity 0x0AD65F3D); its +0x20c is the current target */
    LevelObject *actionObject;    /* +0x1fc the object of the action shown (script addUIAction; cleared by
                                     removeUIAction) */
    uint8  unknown_200[0x04];
    int32    terrainLevelSet;       /* +0x204 script setTerrainLevel: 1 with a level, 0 without */
    uint32   terrainLevel;          /* +0x208 a float (its bits): that level's height */
    int32    field_20c;             /* +0x20c set to 1 by a script addUIText with flag 1 */
    uint32   fadeAlpha;           /* +0x210 GUESS: names (the fade: game_fade); a float (its bits): the
                                     fade plane's alpha factor now */
    struct KHApp *app;            /* +0x214 */
    struct ScriptSequence *sequences[5]; /* +0x218 GUESS: name; the running timed scripts
                                     (game_start_sequence); cleared at creation */
    ISwerveObject *fadePlane;     /* +0x22c the root's node with user id 0x334C8936, drawn only while a
                                     fade runs (picking and rendering disabled at creation) */
    int32    fadeTime;            /* +0x230 ms the fade has left */
    uint32   fadeTarget;          /* +0x234 a float (its bits): the alpha factor the fade ends at */
    uint32   fadeStep;            /* +0x238 a float (its bits): the alpha factor's change per ms */
} Game;                           /* 0x23c bytes */

/* ---- The Swerve object classes' vtables (the ISwerveObject pvt of each class; slots 0-2, AddRef,
 * Release and QueryInterface, are the shared ISwerveObjectVtbl). Each slot is listed with the swv21brew
 * function its swv_InitVtbl_* puts there. Named slots: GUESS names, the JSR-184 methods they implement
 * (from what the function does and how kh.mod calls it); slotN: not identified. */
/* every object class (swv_InitVtbl_Object3D fills them) */
typedef struct SwerveObject3DVtbl {
    ISwerveObjectVtbl object;                                              /* +0x00 slots 0-2 */
    void (*GetUserId)(ISwerveObject *po,int32 *pUserId);                 /* +0x0c slot 3, 0x010350fc */
    int32 (*SetUserId)(ISwerveObject *po,int32 userId);                  /* +0x10 slot 4, 0x01035304 */
    void (*GetAnimationTrackCount)(ISwerveObject *po,int32 *pCount);     /* +0x14 slot 5, 0x01034f74 */
    int32 (*GetAnimationTrack)(ISwerveObject *po,int32 index,ISwerveObject **ppo);
                                                                         /* +0x18 slot 6, 0x01034f00 */
    int32 (*AddAnimationTrack)(ISwerveObject *po,ISwerveObject *track);  /* +0x1c slot 7, 0x01034d24 */
    int32 (*RemoveAnimationTrack)(ISwerveObject *po,ISwerveObject *track); /* +0x20 slot 8, 0x01035270 */
    int32 (*Animate)(ISwerveObject *po,int32 worldTime,int32 *pResult);  /* +0x24 slot 9, 0x01034da8 */
    int32 (*Find)(ISwerveObject *po,int32 userId,ISwerveObject **ppo);   /* +0x28 slot 10, 0x01034e8c */
    int32 (*GetReferences)(ISwerveObject *po,uint32 max,ISwerveObject **refs,uint32 *pCount);
                                                                         /* +0x2c slot 11, 0x01034f94 */
    int32 (*GetUserParameter)(ISwerveObject *po,int32 id,int32 size,void *buffer,int32 *pLength);
                                                                         /* +0x30 slot 12, 0x01035114 */
    int32 (*SetUserParameter)(ISwerveObject *po,int32 id,int32 length,const void *data);
                                                                         /* +0x34 slot 13, 0x01035318 */
    void (*ClearUserParameters)(ISwerveObject *po);                      /* +0x38 slot 14, 0x010352f4 */
    void (*GetUserParameterId)(ISwerveObject *po,int32 index,int32 *pId);
                                                                         /* +0x3c slot 15, 0x01035134 */
    int32 (*GetUserParameterAt)(ISwerveObject *po,int32 index,int32 size,void *buffer,int32 *pLength);
                                                                         /* +0x40 slot 16, 0x0103515c */
    int32 (*Duplicate)(ISwerveObject *po,void *ppo);                     /* +0x44 slot 17, 0x01034e14 */
} SwerveObject3DVtbl;

/* Transformable: Node and Texture2D (swv_InitVtbl_Transformable) */
typedef struct SwerveTransformableVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    void (*GetTranslation)(ISwerveObject *po,void *xyz);                 /* +0x48 slot 18, 0x0103c118 */
    int32 (*SetTranslation)(ISwerveObject *po,void *xyz);                /* +0x4c slot 19, 0x0103c6ec */
    void (*GetScale)(ISwerveObject *po,void *xyz);                       /* +0x50 slot 20, 0x0103c03c */
    int32 (*SetScale)(ISwerveObject *po,void *xyz);                      /* +0x54 slot 21, 0x0103c5e8 */
    void (*GetOrientation)(ISwerveObject *po,void *angleAxis);           /* +0x58 slot 22, 0x0103bfac */
    int32 (*SetOrientation)(ISwerveObject *po,void *angleAxis);          /* +0x5c slot 23, 0x0103c4e8 */
    int32 (*Translate)(ISwerveObject *po,void *xyz);                     /* +0x60 slot 24, 0x0103c784 */
    int32 (*Scale)(ISwerveObject *po,void *xyz);                         /* +0x64 slot 25, 0x0103c450 */
    int32 (*PreRotate)(ISwerveObject *po,void *angleAxis);               /* +0x68 slot 26, 0x0103c350 */
    int32 (*PostRotate)(ISwerveObject *po,void *angleAxis);              /* +0x6c slot 27, 0x0103c250 */
    int32 (*GetTransform)(ISwerveObject *po,ISwerveObject *transform);   /* +0x70 slot 28, 0x0103c094 */
    int32 (*GetCompositeTransform)(ISwerveObject *po,ISwerveObject *transform);
                                                                         /* +0x74 slot 29, 0x0103bf28 */
    int32 (*SetTransform)(ISwerveObject *po,ISwerveObject *transform);   /* +0x78 slot 30, 0x0103c680 */
} SwerveTransformableVtbl;

/* Texture2D: its constructor and JSR-184 1.1's methods but getLevelFilter / getImageFilter (M3G 1.1) */
typedef struct SwerveTexture2DVtbl {
    SwerveTransformableVtbl base;                                        /* +0x00 - +0x78 */
    int32 (*Init)(ISwerveObject *po,ISwerveObject *image);               /* +0x7c slot 31, 0x0103b3ec */
    int32 (*GetImage)(ISwerveObject *po,ISwerveObject **ppo);            /* +0x80 slot 32, 0x0103b290 */
    int32 (*SetImage)(ISwerveObject *po,ISwerveObject *image);           /* +0x84 slot 33, 0x0103b57c */
    void (*GetBlending)(ISwerveObject *po,int32 *pFunc);                 /* +0x88 slot 34, 0x0103b278 */
    int32 (*SetBlending)(ISwerveObject *po,int32 func);                  /* +0x8c slot 35, 0x0103b480 */
    void (*GetBlendColor)(ISwerveObject *po,uint32 *pRGB);               /* +0x90 slot 36, 0x0103b260 */
    void (*SetBlendColor)(ISwerveObject *po,uint32 RGB);                 /* +0x94 slot 37, 0x0103b46c */
    void (*GetWrappingS)(ISwerveObject *po,int32 *pWrapS);               /* +0x98 slot 38, 0x0103b2fc */
    void (*GetWrappingT)(ISwerveObject *po,int32 *pWrapT);               /* +0x9c slot 39, 0x0103b314 */
    int32 (*SetWrapping)(ISwerveObject *po,int32 wrapS,int32 wrapT);     /* +0xa0 slot 40, 0x0103b600 */
    int32 (*SetFiltering)(ISwerveObject *po,int32 levelFilter,int32 imageFilter);
                                                                         /* +0xa4 slot 41, 0x0103b4f0 */
} SwerveTexture2DVtbl;

/* Node: Group, World, Mesh, Camera, Light, Sprite3D (swv_InitVtbl_Node) */
typedef struct SwerveNodeVtbl {
    SwerveTransformableVtbl base;                                        /* +0x00 - +0x78 */
    int32 (*GetParent)(ISwerveObject *po,void *ppo);                     /* +0x7c slot 31, 0x01034934 */
    void (*GetAlphaFactor)(ISwerveObject *po,uint32 *pAlpha);            /* +0x80 slot 32, 0x0103491c */
    int32 (*SetAlphaFactor)(ISwerveObject *po,uint32 alpha);             /* +0x84 slot 33, 0x01034c3c */
    void (*IsRenderingEnabled)(ISwerveObject *po,void *pEnabled);        /* +0x88 slot 34, 0x01034b5c */
    void (*SetRenderingEnable)(ISwerveObject *po,int32 enable);          /* +0x8c slot 35, 0x01034cf0 */
    void (*IsPickingEnabled)(ISwerveObject *po,void *pEnabled);          /* +0x90 slot 36, 0x01034b3c */
    void (*SetPickingEnable)(ISwerveObject *po,int32 enable);            /* +0x94 slot 37, 0x01034cd8 */
    void (*GetScope)(ISwerveObject *po,int32 *pScope);                   /* +0x98 slot 38, 0x010349a0 */
    void (*SetScope)(ISwerveObject *po,int32 scope);                     /* +0x9c slot 39, 0x01034d08 */
    int32 (*GetTransformTo)(ISwerveObject *po,void *target,void *transform,void *pResult);
                                                                         /* +0xa0 slot 40, 0x010349b8 */
    int32 (*SetAlignment)(ISwerveObject *po,void *zReference,int32 zTarget,void *yReference,int32 yTarget);
                                                                         /* +0xa4 slot 41, 0x01034b78 */
    int32 (*Align)(ISwerveObject *po,void *reference);                   /* +0xa8 slot 42, 0x010348b0 */
} SwerveNodeVtbl;

/* Group and World */
typedef struct SwerveGroupVtbl {
    SwerveNodeVtbl base;                                                 /* +0x00 - +0xa8 */
    void (*GetChildCount)(ISwerveObject *po,int32 *pCount);              /* +0xac slot 43, 0x01030360 */
    int32 (*GetChild)(ISwerveObject *po,int32 index,ISwerveObject **ppo); /* +0xb0 slot 44, 0x010302ec */
    int32 (*AddChild)(ISwerveObject *po,void *child);                    /* +0xb4 slot 45, 0x01030220 */
    int32 (*RemoveChild)(ISwerveObject *po,void *child);                 /* +0xb8 slot 46, 0x010305b8 */
    int32 (*Pick)(ISwerveObject *po,int32 scope,void *origin,void *direction,void *ray,void *pHit);
                                                                         /* +0xbc slot 47, 0x010304c0 */
    int32 (*PickCamera)(ISwerveObject *po,int32 scope,uint32 x,uint32 y,void *camera,void *ray,void *pHit);
                                                                         /* +0xc0 slot 48, 0x010303f0 */
} SwerveGroupVtbl;

/* World */
typedef struct SwerveWorldVtbl {
    SwerveGroupVtbl base;                                                /* +0x00 - +0xc0 */
    int32 (*GetActiveCamera)(ISwerveObject *po,void *ppo);               /* +0xc4 slot 49, 0x0103d1ec */
    int32 (*SetActiveCamera)(ISwerveObject *po,void *camera);            /* +0xc8 slot 50, 0x0103d314 */
    int32 (*GetBackground)(ISwerveObject *po,void *ppo);                 /* +0xcc slot 51, 0x0103d258 */
    int32 (*SetBackground)(ISwerveObject *po,void *background);          /* +0xd0 slot 52, 0x0103d398 */
} SwerveWorldVtbl;

/* Mesh, SkinnedMesh, MorphingMesh */
typedef struct SwerveMeshVtbl {
    SwerveNodeVtbl base;                                                 /* +0x00 - +0xa8 */
    int32 (*Init)(ISwerveObject *po,ISwerveObject *vertexBuffer,uint32 submeshCount,
                  const void *indexBuffers,uint32 appearanceCount,const void *appearances);
                                                                         /* +0xac slot 43, 0x01033ec4 */
    int32 (*InitSingle)(ISwerveObject *po,ISwerveObject *vertexBuffer,ISwerveObject *indexBuffer,
                        ISwerveObject *appearance);                      /* +0xb0 slot 44, 0x010340d0 */
    int32 (*GetSubmeshCount)(ISwerveObject *po,void *pCount);            /* +0xb4 slot 45, 0x01033db4 */
    int32 (*GetVertexBuffer)(ISwerveObject *po,void *ppo);               /* +0xb8 slot 46, 0x01033dcc */
    int32 (*GetIndexBuffer)(ISwerveObject *po,int32 index,void *ppo);    /* +0xbc slot 47, 0x01033d40 */
    int32 (*GetAppearance)(ISwerveObject *po,int32 index,void *ppo);     /* +0xc0 slot 48, 0x01033ccc */
    int32 (*SetAppearance)(ISwerveObject *po,int32 index,void *appearance); /* +0xc4 slot 49, 0x0103418c */
} SwerveMeshVtbl;

/* SkinnedMesh */
typedef struct SwerveSkinnedMeshVtbl {
    SwerveMeshVtbl base;                                                 /* +0x00 - +0xc4 */
    int32 (*Init)(ISwerveObject *po,ISwerveObject *vertexBuffer,uint32 submeshCount,
                  const void *indexBuffers,uint32 appearanceCount,const void *appearances,
                  ISwerveObject *skeleton);                              /* +0xc8 slot 50, 0x01038934 */
    int32 (*InitSingle)(ISwerveObject *po,ISwerveObject *vertexBuffer,ISwerveObject *indexBuffer,
                        ISwerveObject *appearance,ISwerveObject *skeleton);
                                                                         /* +0xcc slot 51, 0x01038b54 */
    int32 (*GetSkeleton)(ISwerveObject *po,ISwerveObject **ppo);         /* +0xd0 slot 52, 0x01038878 */
    int32 (*AddTransform)(ISwerveObject *po,ISwerveObject *bone,int32 weight,int32 firstVertex,
                          int32 numVertices);                            /* +0xd4 slot 53, 0x01038794 */
} SwerveSkinnedMeshVtbl;

/* Camera */
typedef struct SwerveCameraVtbl {
    SwerveNodeVtbl base;                                                 /* +0x00 - +0xa8 */
    int32 (*GetProjection)(ISwerveObject *po,int32 size,void *params,void *pType);
                                                                         /* +0xac slot 43, 0x0102e06c */
    int32 (*GetProjectionTransform)(ISwerveObject *po,ISwerveObject *transform,int32 *pType);
                                                                         /* +0xb0 slot 44, 0x0102e0dc */
    int32 (*SetGeneric)(ISwerveObject *po,ISwerveObject *transform);     /* +0xb4 slot 45, 0x0102e1b0 */
    int32 (*SetParallel)(ISwerveObject *po,uint32 height,uint32 aspect,uint32 nearZ,uint32 farZ);
                                                                         /* +0xb8 slot 46, 0x0102e234 */
    int32 (*SetPerspective)(ISwerveObject *po,uint32 fovy,uint32 aspect,uint32 nearZ,uint32 farZ);
                                                                         /* +0xbc slot 47, 0x0102e318 */
} SwerveCameraVtbl;

/* Sprite3D: JSR-184 1.1's eleven methods and its constructor */
typedef struct SwerveSprite3DVtbl {
    SwerveNodeVtbl base;                                                 /* +0x00 - +0xa8 */
    int32 (*Init)(ISwerveObject *po,int32 scaled,ISwerveObject *image,ISwerveObject *appearance);
                                                                         /* +0xac slot 43, 0x01038e84 */
    int32 (*GetAppearance)(ISwerveObject *po,ISwerveObject **ppo);       /* +0xb0 slot 44, 0x01038c8c */
    void (*SetAppearance)(ISwerveObject *po,ISwerveObject *appearance);  /* +0xb4 slot 45, 0x01038f50 */
    int32 (*GetImage)(ISwerveObject *po,ISwerveObject **ppo);            /* +0xb8 slot 46, 0x01038d58 */
    int32 (*SetImage)(ISwerveObject *po,ISwerveObject *image);           /* +0xbc slot 47, 0x01038fe8 */
    void (*GetCropHeight)(ISwerveObject *po,int32 *pHeight);             /* +0xc0 slot 48, 0x01038cf8 */
    void (*GetCropWidth)(ISwerveObject *po,int32 *pWidth);               /* +0xc4 slot 49, 0x01038d10 */
    void (*GetCropX)(ISwerveObject *po,int32 *pX);                       /* +0xc8 slot 50, 0x01038d28 */
    void (*GetCropY)(ISwerveObject *po,int32 *pY);                       /* +0xcc slot 51, 0x01038d40 */
    void (*IsScaled)(ISwerveObject *po,uint8 *pScaled);                  /* +0xd0 slot 52, 0x01038f38 */
    int32 (*SetCrop)(ISwerveObject *po,int32 x,int32 y,int32 width,int32 height);
                                                                         /* +0xd4 slot 53, 0x01038f70 */
} SwerveSprite3DVtbl;

/* Background: JSR-184 1.1's sixteen methods */
typedef struct SwerveBackgroundVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    void (*GetColor)(ISwerveObject *po,uint32 *pColor);                  /* +0x48 slot 18, 0x0102dadc */
    void (*SetColor)(ISwerveObject *po,uint32 argb);                     /* +0x4c slot 19, 0x0102dd80 */
    int32 (*GetImage)(ISwerveObject *po,ISwerveObject **ppImage);        /* +0x50 slot 20, 0x0102dba4 */
    int32 (*SetImage)(ISwerveObject *po,ISwerveObject *pImage);          /* +0x54 slot 21, 0x0102de80 */
    void (*GetImageModeX)(ISwerveObject *po,int32 *pMode);               /* +0x58 slot 22, 0x0102dc10 */
    void (*GetImageModeY)(ISwerveObject *po,int32 *pMode);               /* +0x5c slot 23, 0x0102dc28 */
    void (*GetCropX)(ISwerveObject *po,int32 *pCropX);                   /* +0x60 slot 24, 0x0102db4c */
    void (*GetCropY)(ISwerveObject *po,int32 *pCropY);                   /* +0x64 slot 25, 0x0102db78 */
    void (*GetCropWidth)(ISwerveObject *po,int32 *pCropWidth);           /* +0x68 slot 26, 0x0102db20 */
    void (*GetCropHeight)(ISwerveObject *po,int32 *pCropHeight);         /* +0x6c slot 27, 0x0102daf4 */
    void (*IsColorClearEnabled)(ISwerveObject *po,uint8 *pEnabled);      /* +0x70 slot 28, 0x0102dd50 */
    void (*SetColorClearEnable)(ISwerveObject *po,int32 enable);         /* +0x74 slot 29, 0x0102dd94 */
    void (*IsDepthClearEnabled)(ISwerveObject *po,uint8 *pEnabled);      /* +0x78 slot 30, 0x0102dd68 */
    void (*SetDepthClearEnable)(ISwerveObject *po,int32 enable);         /* +0x7c slot 31, 0x0102de64 */
    int32 (*SetImageMode)(ISwerveObject *po,int32 modeX,int32 modeY);    /* +0x80 slot 32, 0x0102deec */
    int32 (*SetCrop)(ISwerveObject *po,int32 cropX,int32 cropY,int32 width,int32 height);
                                                                         /* +0x84 slot 33, 0x0102ddb0 */
} SwerveBackgroundVtbl;

/* Appearance: JSR-184 1.1's twelve methods, each getter then its setter */
typedef struct SwerveAppearanceVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    void (*GetLayer)(ISwerveObject *po,int32 *pLayer);                   /* +0x48 slot 18, 0x0102d504 */
    int32 (*SetLayer)(ISwerveObject *po,int32 layer);                    /* +0x4c slot 19, 0x0102d788 */
    int32 (*GetMaterial)(ISwerveObject *po,void *ppo);                   /* +0x50 slot 20, 0x0102d51c */
    void (*SetMaterial)(ISwerveObject *po,ISwerveObject *pMaterial);     /* +0x54 slot 21, 0x0102d7f8 */
    int32 (*GetFog)(ISwerveObject *po,ISwerveObject **ppFog);            /* +0x58 slot 22, 0x0102d498 */
    void (*SetFog)(ISwerveObject *po,ISwerveObject *pFog);               /* +0x5c slot 23, 0x0102d768 */
    int32 (*GetCompositingMode)(ISwerveObject *po,ISwerveObject **ppCompositingMode);
                                                                         /* +0x60 slot 24, 0x0102d42c */
    void (*SetCompositingMode)(ISwerveObject *po,ISwerveObject *pCompositingMode);
                                                                         /* +0x64 slot 25, 0x0102d748 */
    int32 (*GetPolygonMode)(ISwerveObject *po,ISwerveObject **ppPolygonMode);
                                                                         /* +0x68 slot 26, 0x0102d588 */
    void (*SetPolygonMode)(ISwerveObject *po,ISwerveObject *pPolygonMode);
                                                                         /* +0x6c slot 27, 0x0102d818 */
    int32 (*GetTexture)(ISwerveObject *po,uint32 index,ISwerveObject **ppTexture);
                                                                         /* +0x70 slot 28, 0x0102d5f4 */
    int32 (*SetTexture)(ISwerveObject *po,uint32 index,ISwerveObject *pTexture);
                                                                         /* +0x74 slot 29, 0x0102d838 */
} SwerveAppearanceVtbl;

/* CompositingMode: JSR-184 1.1's fifteen methods (the game does not call them) */
typedef struct SwerveCompositingModeVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    void (*GetAlphaThreshold)(ISwerveObject *po,uint32 *pThreshold);     /* +0x48 slot 18, 0x0102e4ac */
    int32 (*SetAlphaThreshold)(ISwerveObject *po,uint32 threshold);      /* +0x4c slot 19, 0x0102e66c */
    void (*GetBlending)(ISwerveObject *po,int32 *pMode);                 /* +0x50 slot 20, 0x0102e4c4 */
    int32 (*SetBlending)(ISwerveObject *po,int32 blending);              /* +0x54 slot 21, 0x0102e724 */
    void (*IsColorWriteEnabled)(ISwerveObject *po,uint8 *pEnabled);      /* +0x58 slot 22, 0x0102e624 */
    void (*SetColorWriteEnable)(ISwerveObject *po,int32 enable);         /* +0x5c slot 23, 0x0102e794 */
    void (*IsAlphaWriteEnabled)(ISwerveObject *po,uint8 *pEnabled);      /* +0x60 slot 24, 0x0102e60c */
    void (*SetAlphaWriteEnable)(ISwerveObject *po,int32 enable);         /* +0x64 slot 25, 0x0102e708 */
    void (*IsDepthWriteEnabled)(ISwerveObject *po,uint8 *pEnabled);      /* +0x68 slot 26, 0x0102e654 */
    void (*SetDepthWriteEnable)(ISwerveObject *po,int32 enable);         /* +0x6c slot 27, 0x0102e844 */
    void (*IsDepthTestEnabled)(ISwerveObject *po,uint8 *pEnabled);       /* +0x70 slot 28, 0x0102e63c */
    void (*SetDepthTestEnable)(ISwerveObject *po,int32 enable);          /* +0x74 slot 29, 0x0102e828 */
    void (*GetDepthOffsetFactor)(ISwerveObject *po,uint32 *pFactor);     /* +0x78 slot 30, 0x0102e4dc */
    void (*GetDepthOffsetUnits)(ISwerveObject *po,uint32 *pUnits);       /* +0x7c slot 31, 0x0102e4f4 */
    int32 (*SetDepthOffset)(ISwerveObject *po,uint32 factor,uint32 units);
                                                                         /* +0x80 slot 32, 0x0102e7b0 */
} SwerveCompositingModeVtbl;

/* Material (target: AMBIENT 0x400, DIFFUSE 0x800, EMISSIVE 0x1000, SPECULAR 0x2000) */
typedef struct SwerveMaterialVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    void (*GetShininess)(ISwerveObject *po,uint32 *pShininess);          /* +0x48 slot 18, 0x01033aac */
    int32 (*SetShininess)(ISwerveObject *po,uint32 shininess);           /* +0x4c slot 19, 0x01033bb4 */
    void (*IsVertexColorTrackingEnabled)(ISwerveObject *po,uint8 *pEnabled);
                                                                         /* +0x50 slot 20, 0x01033b34 */
    void (*SetVertexColorTrackingEnable)(ISwerveObject *po,int32 enable);
                                                                         /* +0x54 slot 21, 0x01033c50 */
    int32 (*GetColor)(ISwerveObject *po,int32 target,void *pColor);      /* +0x58 slot 22, 0x01033a24 */
    int32 (*SetColor)(ISwerveObject *po,int32 target,uint32 argb);       /* +0x5c slot 23, 0x01033b4c */
} SwerveMaterialVtbl;

/* PolygonMode: JSR-184 1.0's ten methods, in this order (culling CULL_BACK 0xa0 .. CULL_NONE 0xa2,
 * shading SHADE_FLAT 0xa4 / SHADE_SMOOTH 0xa5, winding WINDING_CCW 0xa8 / WINDING_CW 0xa9) */
typedef struct SwervePolygonModeVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    void (*GetCulling)(ISwerveObject *po,int32 *pCulling);               /* +0x48 slot 18, 0x01037fa0 */
    int32 (*SetCulling)(ISwerveObject *po,int32 culling);                /* +0x4c slot 19, 0x010380d0 */
    void (*GetShading)(ISwerveObject *po,int32 *pShading);               /* +0x50 slot 20, 0x01037fc0 */
    int32 (*SetShading)(ISwerveObject *po,int32 shading);                /* +0x54 slot 21, 0x01038178 */
    void (*GetWinding)(ISwerveObject *po,int32 *pWinding);               /* +0x58 slot 22, 0x01037fe0 */
    int32 (*SetWinding)(ISwerveObject *po,int32 winding);                /* +0x5c slot 23, 0x01038208 */
    void (*SetLocalCameraLightingEnable)(ISwerveObject *po,int32 enable);
                                                                         /* +0x60 slot 24, 0x01038148 */
    void (*SetPerspectiveCorrectionEnable)(ISwerveObject *po,int32 enable);
                                                                         /* +0x64 slot 25, 0x01038160 */
    void (*IsTwoSidedLightingEnabled)(ISwerveObject *po,uint8 *pEnabled); /* +0x68 slot 26, 0x010380b0 */
    void (*SetTwoSidedLightingEnable)(ISwerveObject *po,int32 enable);   /* +0x6c slot 27, 0x010381f0 */
} SwervePolygonModeVtbl;

/* VertexBuffer: the eleven methods of JSR-184 1.1 VertexBuffer, as get / set pairs (all checked) */
typedef struct SwerveVertexBufferVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    /* slots 18 - 21: the colours / normals names corrected (were swapped): slot 19's native
       swvVertexBuffer_SetNormalsValue enforces JSR-184 1.1 VertexBuffer.setNormals' rule (+0x28), slot
       21's swvVertexBuffer_SetColorsValue setColors' (+0x2c) */
    int32 (*GetNormals)(ISwerveObject *po,ISwerveObject **ppo);          /* +0x48 slot 18, 0x0103cd2c */
    int32 (*SetNormals)(ISwerveObject *po,ISwerveObject *normals);       /* +0x4c slot 19, 0x0103cff0 */
    int32 (*GetColors)(ISwerveObject *po,ISwerveObject **ppo);           /* +0x50 slot 20, 0x0103cca8 */
    int32 (*SetColors)(ISwerveObject *po,ISwerveObject *colors);         /* +0x54 slot 21, 0x0103cf70 */
    void (*GetDefaultColor)(ISwerveObject *po,uint32 *pArgb);            /* +0x58 slot 22, 0x0103cd14 */
    void (*SetDefaultColor)(ISwerveObject *po,uint32 argb);              /* +0x5c slot 23, 0x0103cfdc */
    int32 (*GetVertexCount)(ISwerveObject *po,void *pCount);             /* +0x60 slot 24, 0x0103ce98 */
    int32 (*GetPositions)(ISwerveObject *po,int32 size,void *scaleBias,void *ppo);
                                                                         /* +0x64 slot 25, 0x0103cd98 */
    int32 (*SetPositions)();                                             /* +0x68 slot 26, 0x0103d05c */
    int32 (*GetTexCoords)();                                             /* +0x6c slot 27, 0x0103ce14 */
    int32 (*SetTexCoords)();                                             /* +0x70 slot 28, 0x0103d0f0 */
} SwerveVertexBufferVtbl;

/* TriangleStripArray (IndexBuffer adds no slots) */
typedef struct SwerveTriangleStripArrayVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    int32 (*InitImplicit)(ISwerveObject *po,int32 firstIndex,int32 stripCount,const int32 *stripLengths);
                                                                         /* +0x48 slot 18, 0x0103c944 */
    int32 (*InitExplicit)(ISwerveObject *po,int32 indexCount,const int32 *indices,int32 stripCount,
                          const int32 *stripLengths);                    /* +0x4c slot 19, 0x0103c8ac */
} SwerveTriangleStripArrayVtbl;

/* AnimationTrack: JSR-184 1.1's constructor checks (Init) and four methods */
typedef struct SwerveAnimationTrackVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    int32 (*Init)(ISwerveObject *po,ISwerveObject *pSequence,int32 property);
                                                                         /* +0x48 slot 18, 0x0102d310 */
    int32 (*GetController)(ISwerveObject *po,ISwerveObject **ppo);       /* +0x4c slot 19, 0x0102d1c0 */
    void (*SetController)(ISwerveObject *po,ISwerveObject *pController);  /* +0x50 slot 20, 0x0102d3ac */
    int32 (*GetKeyframeSequence)(ISwerveObject *po,ISwerveObject **ppo); /* +0x54 slot 21, 0x0102d22c */
    void (*GetTargetProperty)(ISwerveObject *po,int32 *pProperty);       /* +0x58 slot 22, 0x0102d298 */
} SwerveAnimationTrackVtbl;

/* KeyframeSequence */
typedef struct SwerveKeyframeSequenceVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    int32 (*Init)(ISwerveObject *po,int32 keyframeCount,int32 componentCount,int32 interpolation);
                                                                         /* +0x48 slot 18, 0x01032b70 */
    void (*GetDuration)(ISwerveObject *po,int32 *pDuration);             /* +0x4c slot 19, 0x01032ac0 */
    int32 (*SetDuration)(ISwerveObject *po,int32 duration);              /* +0x50 slot 20, 0x01032c10 */
    void (*GetRepeatMode)(ISwerveObject *po,int32 *pMode);               /* +0x54 slot 21, 0x01032ad8 */
    int32 (*SetRepeatMode)(ISwerveObject *po,int32 mode);                /* +0x58 slot 22, 0x01032d20 */
    int32 (*SetKeyframe)(ISwerveObject *po,int32 index,int32 time,int32 valueLength,const uint32 *value);
                                                                         /* +0x5c slot 23, 0x01032c84 */
    int32 (*SetValidRange)(ISwerveObject *po,int32 first,int32 last);    /* +0x60 slot 24, 0x01032d90 */
} SwerveKeyframeSequenceVtbl;

/* AnimationController: JSR-184 1.0's nine methods, in this order (the times are int32, the weight,
 * speed and sequence times floats as their bits) */
typedef struct SwerveAnimationControllerVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    void (*GetWeight)(ISwerveObject *po,uint32 *pWeight);                /* +0x48 slot 18, 0x0102cecc */
    int32 (*SetWeight)(ISwerveObject *po,uint32 weight);                 /* +0x4c slot 19, 0x0102d0d4 */
    void (*GetActiveIntervalStart)(ISwerveObject *po,int32 *pStart);     /* +0x50 slot 20, 0x0102ce74 */
    void (*GetActiveIntervalEnd)(ISwerveObject *po,int32 *pEnd);         /* +0x54 slot 21, 0x0102ce5c */
    void (*GetSpeed)(ISwerveObject *po,uint32 *pSpeed);                  /* +0x58 slot 22, 0x0102ceac */
    int32 (*SetActiveInterval)(ISwerveObject *po,int32 start,int32 end); /* +0x5c slot 23, 0x0102cf84 */
    void (*GetPosition)(ISwerveObject *po,int32 worldTime,uint32 *pSequenceTime);
                                                                         /* +0x60 slot 24, 0x0102ce8c */
    int32 (*SetPosition)(ISwerveObject *po,uint32 sequenceTime,int32 worldTime);
                                                                         /* +0x64 slot 25, 0x0102cfec */
    int32 (*SetSpeed)(ISwerveObject *po,uint32 speed,int32 worldTime);   /* +0x68 slot 26, 0x0102d060 */
} SwerveAnimationControllerVtbl;

/* Loader (not an Object3D) */
typedef struct SwerveLoaderVtbl {
    ISwerveObjectVtbl object;                                              /* +0x00 slots 0-2 */
    int32 (*LoadBuffer)(ISwerveObject *po,int32 length,const void *data); /* +0x0c slot 3, 0x01039a28 */
    int32 (*Load)(ISwerveObject *po,void *name);                         /* +0x10 slot 4, 0x01039aac */
    int32 (*GetObjectCount)(ISwerveObject *po,void *pCount);             /* +0x14 slot 5, 0x01039a10 */
    int32 (*GetObject)(ISwerveObject *po,int32 index,void *ppo);         /* +0x18 slot 6, 0x010399c4 */
} SwerveLoaderVtbl;

/* RayIntersection (not an Object3D) */
typedef struct SwerveRayIntersectionVtbl {
    ISwerveObjectVtbl object;                                              /* +0x00 slots 0-2 */
    int32 (*GetDistance)(ISwerveObject *po,void *pDistance);             /* +0x0c slot 3, 0x01038340 */
    int32 (*GetIntersected)(ISwerveObject *po,ISwerveObject **ppo);      /* +0x10 slot 4, 0x01038358 */
    void (*GetSubmeshIndex)(ISwerveObject *po,int32 *pIndex);            /* +0x14 slot 5, 0x01038488 */
    void (*GetNormalX)(ISwerveObject *po,uint32 *pX);                    /* +0x18 slot 6, 0x010383c4 */
    void (*GetNormalY)(ISwerveObject *po,uint32 *pY);                    /* +0x1c slot 7, 0x010383dc */
    void (*GetNormalZ)(ISwerveObject *po,uint32 *pZ);                    /* +0x20 slot 8, 0x010383f4 */
    int32 (*GetTextureS)(ISwerveObject *po,uint32 index,uint32 *pCoord); /* +0x24 slot 9, 0x010384a0 */
    int32 (*GetTextureT)(ISwerveObject *po,uint32 index,uint32 *pCoord); /* +0x28 slot 10, 0x01038518 */
    int32 (*GetRay)(ISwerveObject *po,int32 length,uint32 *ray);         /* +0x2c slot 11, 0x0103840c */
} SwerveRayIntersectionVtbl;

/* Transform (not an Object3D) */
typedef struct SwerveTransformVtbl {
    ISwerveObjectVtbl object;                                              /* +0x00 slots 0-2 */
    int32 (*InitCopy)(ISwerveObject *po,ISwerveObject *source);          /* +0x0c slot 3, 0x0103b84c */
    int32 (*Get)(ISwerveObject *po,int32 length,uint32 *matrix);         /* +0x10 slot 4, 0x0103b6ec */
    int32 (*SetMatrix)(ISwerveObject *po,int32 length,const uint32 *matrix); /* +0x14 slot 5, 0x0103bce8 */
    int32 (*Set)(ISwerveObject *po,ISwerveObject *source);               /* +0x18 slot 6, 0x0103bd64 */
    void (*SetIdentity)(ISwerveObject *po);                              /* +0x1c slot 7, 0x0103bcd8 */
    int32 (*Invert)(ISwerveObject *po);                                  /* +0x20 slot 8, 0x0103b8cc */
    int32 (*PostMultiply)(ISwerveObject *po,ISwerveObject *other);       /* +0x24 slot 9, 0x0103b924 */
    int32 (*PostRotate)(ISwerveObject *po,const uint32 *angleAxis);      /* +0x28 slot 10, 0x0103b9a8 */
    int32 (*PostRotateQuat)(ISwerveObject *po,const uint32 *quaternion); /* +0x2c slot 11, 0x0103baa8 */
    int32 (*PostScale)(ISwerveObject *po,const uint32 *scale);           /* +0x30 slot 12, 0x0103bba8 */
    int32 (*PostTranslate)(ISwerveObject *po,const uint32 *translation); /* +0x34 slot 13, 0x0103bc40 */
    int32 (*TransformArray)(ISwerveObject *po,void *vertexArray,int32 count,void *out,int32 w);
                                                                         /* +0x38 slot 14, 0x0103bde8 */
    int32 (*TransformVector)(ISwerveObject *po,int32 length,uint32 *vectors); /* +0x3c slot 15, 0x0103be9c */
    int32 (*Transpose)(ISwerveObject *po);                               /* +0x40 slot 16, 0x0103bf18 */
} SwerveTransformVtbl;

/* Fog: JSR-184 1.1's nine methods (getColor .. setLinear; the floats as their bits) */
typedef struct SwerveFogVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    void (*GetColor)(ISwerveObject *po,uint32 *pRGB);                    /* +0x48 slot 18, 0x0102ea40 */
    void (*SetColor)(ISwerveObject *po,uint32 RGB);                      /* +0x4c slot 19, 0x0102eb5c */
    void (*GetDensity)(ISwerveObject *po,uint32 *pDensity);              /* +0x50 slot 20, 0x0102ea5c */
    int32 (*SetDensity)(ISwerveObject *po,uint32 density);               /* +0x54 slot 21, 0x0102eb74 */
    void (*GetMode)(ISwerveObject *po,int32 *pMode);                     /* +0x58 slot 22, 0x0102ea8c */
    int32 (*SetMode)(ISwerveObject *po,int32 mode);                      /* +0x5c slot 23, 0x0102ec78 */
    void (*GetNearDistance)(ISwerveObject *po,uint32 *pNear);            /* +0x60 slot 24, 0x0102eaa4 */
    void (*GetFarDistance)(ISwerveObject *po,uint32 *pFar);              /* +0x64 slot 25, 0x0102ea74 */
    int32 (*SetLinear)(ISwerveObject *po,uint32 nearZ,uint32 farZ);      /* +0x68 slot 26, 0x0102ebf8 */
} SwerveFogVtbl;

/* Image2D: its constructors and JSR-184 1.1's methods (DepthImage extends it) */
typedef struct SwerveImage2DVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    int32 (*InitFromPixels)(ISwerveObject *po,int32 format,int32 width,int32 height,int32 size,
                            const uint8 *pixels);
                                                                         /* +0x48 slot 18, 0x01030c54 */
    int32 (*InitFromPalette)(ISwerveObject *po,int32 format,int32 width,int32 height,int32 indexSize,
                             const uint8 *indices,int32 paletteSize,const uint8 *palette);
                                                                         /* +0x4c slot 19, 0x01030dbc */
    int32 (*InitEmpty)(ISwerveObject *po,int32 format,int32 width,int32 height);
                                                                         /* +0x50 slot 20, 0x01030d14 */
    int32 (*InitEmptyEx)(ISwerveObject *po,int32 format,int32 width,int32 height,int32 immutable);
                                                                         /* +0x54 slot 21, 0x01030e98 */
    void (*GetFormat)(ISwerveObject *po,int32 *pFormat);                 /* +0x58 slot 22, 0x01030acc */
    void (*GetWidth)(ISwerveObject *po,int32 *pWidth);                   /* +0x5c slot 23, 0x01030b58 */
    void (*GetHeight)(ISwerveObject *po,int32 *pHeight);                 /* +0x60 slot 24, 0x01030ae4 */
    void (*GetPixels)(ISwerveObject *po,void **pPixels);                 /* +0x64 slot 25, 0x01030b38 */
    void (*GetPalette)(ISwerveObject *po,uint16 **pPalette);             /* +0x68 slot 26, 0x01030b10 */
    void (*GetAlphaPlane)(ISwerveObject *po,uint8 **pAlpha);             /* +0x6c slot 27, 0x01030aac */
    void (*IsMutable)(ISwerveObject *po,uint8 *pMutable);                /* +0x70 slot 28, 0x01030f48 */
    int32 (*Set)(ISwerveObject *po,int32 x,int32 y,int32 width,int32 height,int32 size,
                 const uint8 *pixels);
                                                                         /* +0x74 slot 29, 0x01030f60 */
} SwerveImage2DVtbl;

/* DepthImage (Swerve's own class; GUESS: names) */
typedef struct SwerveDepthImageVtbl {
    SwerveImage2DVtbl base;                                              /* +0x00 - +0x74 */
    int32 (*Init)(ISwerveObject *po,int32 width,int32 height,int32 length,const uint8 *data);
                                                                         /* +0x78 slot 30, 0x0103937c */
    int32 (*InitEmpty)(ISwerveObject *po,int32 width,int32 height);      /* +0x7c slot 31, 0x01039424 */
    void (*GetDepthScale)(ISwerveObject *po,uint32 *pScale);             /* +0x80 slot 32, 0x010392f4 */
    int32 (*SetDepthScale)(ISwerveObject *po,uint32 scale);              /* +0x84 slot 33, 0x01039510 */
    void (*GetDepthOffset)(ISwerveObject *po,uint32 *pOffset);           /* +0x88 slot 34, 0x010392dc */
    int32 (*SetDepthOffset)(ISwerveObject *po,uint32 offset);            /* +0x8c slot 35, 0x010394ac */
} SwerveDepthImageVtbl;

/* Light: JSR-184 1.1's fourteen methods (the floats as their bits) */
typedef struct SwerveLightVtbl {
    SwerveNodeVtbl base;                                                 /* +0x00 - +0xa8 */
    void (*GetMode)(ISwerveObject *po,int32 *pMode);                     /* +0xac slot 43, 0x01032ebc */
    int32 (*SetMode)(ISwerveObject *po,int32 mode);                      /* +0xb0 slot 44, 0x01033174 */
    void (*GetColor)(ISwerveObject *po,uint32 *pRGB);                    /* +0xb4 slot 45, 0x01032e58 */
    void (*SetColor)(ISwerveObject *po,uint32 RGB);                      /* +0xb8 slot 46, 0x010330f8 */
    void (*GetIntensity)(ISwerveObject *po,uint32 *pIntensity);          /* +0xbc slot 47, 0x01032e8c */
    int32 (*SetIntensity)(ISwerveObject *po,uint32 intensity);           /* +0xc0 slot 48, 0x01033108 */
    void (*GetSpotAngle)(ISwerveObject *po,uint32 *pAngle);              /* +0xc4 slot 49, 0x01032eec */
    int32 (*SetSpotAngle)(ISwerveObject *po,uint32 angle);               /* +0xc8 slot 50, 0x010331ec */
    void (*GetSpotExponent)(ISwerveObject *po,uint32 *pExponent);        /* +0xcc slot 51, 0x01032f04 */
    int32 (*SetSpotExponent)(ISwerveObject *po,uint32 exponent);         /* +0xd0 slot 52, 0x01033294 */
    void (*GetConstantAttenuation)(ISwerveObject *po,uint32 *pConstant); /* +0xd4 slot 53, 0x01032e74 */
    void (*GetLinearAttenuation)(ISwerveObject *po,uint32 *pLinear);     /* +0xd8 slot 54, 0x01032ea4 */
    void (*GetQuadraticAttenuation)(ISwerveObject *po,uint32 *pQuadratic);
                                                                         /* +0xdc slot 55, 0x01032ed4 */
    int32 (*SetAttenuation)(ISwerveObject *po,uint32 constant,uint32 linear,uint32 quadratic);
                                                                         /* +0xe0 slot 56, 0x0103300c */
} SwerveLightVtbl;

/* MorphingMesh: its constructors and JSR-184 1.1's methods */
typedef struct SwerveMorphingMeshVtbl {
    SwerveMeshVtbl base;                                                 /* +0x00 - +0xc4 */
    int32 (*Init)(ISwerveObject *po,ISwerveObject *vertexBuffer,uint32 targetCount,
                  ISwerveObject **targets,uint32 submeshCount,ISwerveObject **indexBuffers,
                  uint32 appearanceCount,ISwerveObject **appearances);
                                                                         /* +0xc8 slot 50, 0x010343f4 */
    int32 (*InitSingle)(ISwerveObject *po,ISwerveObject *vertexBuffer,uint32 targetCount,
                        ISwerveObject **targets,ISwerveObject *indexBuffer,
                        ISwerveObject *appearance);
                                                                         /* +0xcc slot 51, 0x010346bc */
    void (*GetMorphTargetCount)(ISwerveObject *po,int32 *pCount);        /* +0xd0 slot 52, 0x010342f0 */
    int32 (*GetMorphTarget)(ISwerveObject *po,int32 index,ISwerveObject **ppo);
                                                                         /* +0xd4 slot 53, 0x01034260 */
    int32 (*GetWeights)(ISwerveObject *po,int32 count,uint32 *weights);  /* +0xd8 slot 54, 0x01034308 */
    int32 (*SetWeights)(ISwerveObject *po,int32 count,const uint32 *weights);
                                                                         /* +0xdc slot 55, 0x01034834 */
} SwerveMorphingMeshVtbl;

/* VertexArray: its constructor and set(short[]) / set(byte[]) */
typedef struct SwerveVertexArrayVtbl {
    SwerveObject3DVtbl base;                                             /* +0x00 - +0x44 */
    int32 (*Init)(ISwerveObject *po,int32 vertexCount,int32 componentCount,int32 componentSize);
                                                                         /* +0x48 slot 18, 0x0103ca64 */
    int32 (*SetShorts)(ISwerveObject *po,int32 firstVertex,int32 numVertices,int32 length,
                       const int16 *values);
                                                                         /* +0x4c slot 19, 0x0103cb10 */
    int32 (*SetBytes)(ISwerveObject *po,int32 firstVertex,int32 numVertices,int32 length,
                      const int8 *values);
                                                                         /* +0x50 slot 20, 0x0103cbac */
} SwerveVertexArrayVtbl;

/* ---- The scene's animations (GUESS: names) -------------------------------------------------------
 * KHApp.animations (1820 bytes, animations_create). A table of up to 100 animations, one per animation
 * controller of the loaded scene, keyed by the controller's user id (animations_add_from_scene); the
 * game refers to an animation by its index. A slot is free when its user id is -1. Each animation is
 * played at a speed from a position that animations_set_position hands to its controller (looked up by
 * user id in the world the first time). */
typedef struct Animations {
    struct KHApp *app;            /* +0x000 GetAppInstance() at creation */
    ISwerveObject *world;         /* +0x004 GUESS: the scene's World; controllers are found in it (Find);
                                     animations_drop_missing uses KHApp.pObj6c instead */
    int32    elapsed;               /* +0x008 ms since the last update (animations_update) */
    int32    worldTime;             /* +0x00c the time the controllers are set at (animations_update) */
    int32    userIds[100]; /* +0x010 the controllers' user ids (animations_find); -1 = free slot */
    int32    durations[100];        /* +0x1a0 the longest keyframe sequence of each controller
                                     (animations_get_duration) */
    uint8  states[100];           /* +0x330 0 free (animations_reset); 1 added, never played (stopped at the
                                     next update); 2 playing once (becomes 4 at its end); 3 looping; 4 stopped
                                     or finished (animations_stop, animations_finish, animations_update) */
    uint8  priorities[100];       /* +0x394 2 when added; on a character's animation channel a new animation
                                     replaces the playing one only when its priority is not lower
                                     (character_play_animation) */
    uint32 speeds[100];           /* +0x3f8 floats (their bits), 1.0 when added (animations_set_speed) */
    int32    positions[100];        /* +0x588 where each one plays from: 0, or its last frame when its speed is
                                     not above 0 */
    ISwerveObject **controllers;  /* +0x718 100 controllers, found by user id when first played; 0 until then
                                     and after animations_release_controllers */
} Animations;                     /* 0x71c bytes */

/* ---- The opening sequence (GUESS: names) ----------------------------------------------------------
 * KHApp.intro (0xa4 bytes, intro_create): stage 0 waits 2 s, stage 1 plays one animation of its scene
 * to the end, stage 2 runs the title scene's timeline (11 animations, each shown between its start and
 * end time), opens the title menu (screen 0x5a, GUESS) at 4.2 s and loops 4467..13802 ms behind it.
 * Each stage change loads the stage's scene (intro_load_scene). The select key skips to the menu
 * (intro_on_key).
 * A return to the title creates it at stage 2. */
typedef struct Intro {
    int32    running;               /* +0x00 0 at creation; intro_update does nothing until it is set */
    struct KHApp *app;            /* +0x04 GetAppInstance() at creation */
    ISwerveObject *character;     /* +0x08 GUESS: name; the title's character ("character.grp", loaded into
                                     characterGroup by intro_load_scene); 0 at creation */
    ISwerveObject *characterGroup; /* +0x0c the group 0x3E11FC00 of "intro.m3g" it stands in */
    int32    animation;             /* +0x10 stage 1's animation (an Animations index) */
    int32    timelineAnimations[11];   /* +0x14 stage 2's animations */
    int32    starts[11];            /* +0x40 when each of them starts (ms into stage 2) */
    int32    ends[11];              /* +0x6c when each ends */
    int32    time;                  /* +0x98 ms since the stage started */
    int32    stage;                 /* +0x9c 0, 1, 2 */
    int32    menuOpened;            /* +0xa0 stage 2 has opened the title menu */
} Intro;                          /* 0xa4 bytes */

/* ---- Enemies and combat regions (GUESS: names) ----------------------------------------------
 * A CombatRegion ("CombatRegion" level object, kind 4) is a place in a level that sends enemies in
 * waves: combat_region_setup reads its parameters from the level data, combat_region_update runs its
 * waves and updates its enemies. Each Enemy (0x280 bytes, enemy_create) waits until the region lets it
 * appear (combat_region_take_one), then lives through the states of enemy_update. */
struct CombatRegion;

/* The items an combat region's enemies drop (100 bytes, item_drops_create; GUESS: names): 10 slots, each
 * an item on the ground for a limited time. A slot is free when its timeLeft is 0
 * (item_drops_find_free_slot). item_drops_spawn drops items into free slots; item_drops_update counts the
 * times down and gives the reward when the player picks one up. */
typedef struct ItemDrops {
    struct KHApp *app;            /* +0x00 GetAppInstance() at creation */
    int32    entities[10];          /* +0x04 the item shown in each slot: the objects "ball1" - "ball10" */
    uint8  kinds[10];             /* +0x2c 0: health +1.0, 1: MP +1, 2: munny */
    uint8  unknown_36[0x02];
    int32    timeLeft[10];          /* +0x38 ms the item stays on the ground; 0 = free slot */
    uint32 munnyPerPickup;        /* +0x60 a float (its bits): 1.0, or 2.0 when the region's field_120 >= 5 */
} ItemDrops;                      /* 100 bytes */

/* The enemy class's vtable (VTABLE_00101680 in kh_mod.h; GUESS: names). */
typedef struct EnemyVtbl {
    void   (*reset)(void *self);              /* +0x00 slot 0, enemy_setup_type (run with enterMode2) */
    void   (*update)(void *self,int32 now,int32 elapsed);                 /* +0x04 slot 1, enemy_update */
    void   (*enterMode1)(void *self); /* +0x08 slot 2, enemy_enter_mode_1 */
    void   (*enterMode2)(void *self); /* +0x0c slot 3, enemy_enter_mode_2 */
    void   (*enterMode3)(void *self); /* +0x10 slot 4, enemy_enter_mode_3 */
    uint32 (*takeHit)(void *self,int32 targetNumber,uint32 damage,uint32 x,uint32 y,uint32 z,
                      int32 playerState);                                /* +0x14 slot 5, enemy_take_hit */
    uint32 (*getHealth)(void *self); /* +0x18 slot 6, enemy_get_health */
    int32  (*isWaiting)(void *self); /* +0x1c slot 7, enemy_is_waiting */
} EnemyVtbl;

typedef struct Enemy {
    const EnemyVtbl *vtable;      /* +0x000 slots hold self-relative offsets; +4 is enemy_update, 0 and
                                     +0xc run when the region's field_148 is set */
    uint32   playerPoint[3];      /* +0x004 GUESS: name; floats (their bits): the point near the player it
                                     aims at, set every update (enemy_get_player_point) */
    uint32   position[3];         /* +0x010 GUESS: name; floats (their bits): its model's (field_20)
                                     position, read every update (level_object_get_position) */
    int32    number;                /* +0x01c 1, 2, ...: its place among the region's enemies */
    int32    field_20;              /* +0x020 GUESS: its model (an object) */
    int32    field_24;              /* +0x024 */
    int32    field_28;              /* +0x028 an object; level_object_set_visible(field_28, 0) when it
                                     dies */
    LevelObject *field_2c;        /* +0x02c type 2: the object 0x3B68CA5D (enemy_setup_type) */
    uint32 startPosition[3];      /* +0x030 floats (their bits): its object's position at setup;
                                     enemy_spawn puts it back there when field_278 is set */
    uint32 health;                /* +0x03c a float (its bits); > 0 alive, shown in the health bar */
    struct CombatRegion *region; /* +0x040 the region that created it */
    int32    animations[7];         /* +0x044 GUESS: names; its animations' indexes (animations_find,
                                     enemy_setup_type); [0] played looping while it hops (enemy_hop_away),
                                     [2] the lunge's (enemy_lunge) */
    int32    field_60;              /* +0x060 */
    int32    field_64;              /* +0x064 an animation: types 5 and 8 play it once to end an attack
                                     (enemy_end_attack) */
    int32    field_68;              /* +0x068 set once that animation has started */
    LevelObject *field_6c;        /* +0x06c the objects 0x11218F6E and 0x2E48DA58 (enemy_setup_type) */
    LevelObject *field_70;        /* +0x070 */
    struct KHApp *app;            /* +0x074 GetAppInstance() at creation */
    uint32   field_78;            /* +0x078 floats (their bits) by type (enemy_setup_type) */
    uint32   field_7c;            /* +0x07c */
    int32    mode;                  /* +0x080 1: the code at 0x0011db34 runs instead of the states
                                     (field_90); 3 the enemy whose turn it is, 2 the others
                                     (combat_region_update_turns) */
    int32    field_84;              /* +0x084 a state machine: 3001 first (enemy_reset_states) */
    int32    field_88;              /* +0x088 a state machine: 2001 first; 2004: the alive behaviour runs even
                                     at 0 health, and the recoil after a full hit (enemy_take_hit); in
                                     2005 - 2008 an ordinary swing hurts it */
    int32    field_8c;              /* +0x08c a state machine: 6001 first */
    int32    field_90;              /* +0x090 the state while mode is 1: 7001, 7002, 7003 */
    int32    firstAttack;           /* +0x094 GUESS: names; its turn's attacks (enemy_turn): 2005 leap
                                     or 2006 swing, */
    int32    secondAttack;          /* +0x098 then 2007 lunge or 2008 plain attack */
    int32    field_9c;              /* +0x09c a state machine: 4001 first */
    int32    waitState;             /* +0x0a0 enemy_wait: 5001 idle, 5002 waiting */
    int32    state;                 /* +0x0a4 1001 waiting, 1002 alive, 1003 dying, 1004 gone */
    uint32   walkStart[3];        /* +0x0a8 GUESS: names. Floats (their bits): where its walk starts, its
                                     position when enemy_roam plans one */
    uint32   walk[2];             /* +0x0b4 the walk (x, y): planned as the whole step, fitted by
                                     enemy_fit_walk, then made a speed (per ms) */
    int32    waitUntil;             /* +0x0bc enemy_wait: the time (ms) the wait ends */
    int32    lastStepTime;          /* +0x0c0 GUESS: name; the time (ms) of its last closing-in step
                                     (enemy_close_in) */
    int32    walkStartTime;         /* +0x0c4 the time (ms) its walk started */
    int32    walkDuration;          /* +0x0c8 the walk's length in ms (|walk| * walkPace) */
    int32    roamUntil;             /* +0x0cc GUESS: name; the time (ms) it roams until, between turns
                                     (state 2003, enemy_turn) */
    uint32   walkDistance;        /* +0x0d0 a float (its bits): the squared distance to the player's
                                     point, kept by enemy_roam */
    uint8  unknown_d4[0x18];
    uint32   field_ec;            /* +0x0ec floats (their bits) by type: 0.5 and 1.75 by default */
    uint32   field_f0;            /* +0x0f0 (enemy_setup_type) */
    int32    turnCount;             /* +0x0f4 GUESS: name; its turns so far: they pick its attacks */
    int32    walkAway;              /* +0x0f8 1: the walk was picked away from the player (the next tries
                                     take the next directions); 0: at random */
    int32    walkDirection;         /* +0x0fc the index in ENEMY_WALK_DIRECTIONS */
    int32    animation;             /* +0x100 GUESS: name; the animation it plays (enemy_play_animation), -1
                                     none */
    int32    type;                  /* +0x104 1-11, from the region's enemy name (combat_region_setup) */
    int32    field_108;             /* +0x108 when set (or for type 2) its health bar is shown */
    int32    alwaysHurt;            /* +0x10c GUESS: name; set for types 2 - 9 (enemy_setup_type): every
                                     hit in range is a full hit (enemy_take_hit) */
    int32    ignoresState7;         /* +0x110 GUESS: name; set for type 9: hits in player state 7 are
                                     ignored */
    uint32   walkRange;           /* +0x114 GUESS: name. A float (its bits): the squared distance below
                                     which enemy_roam walks away from the player */
    int32    walkPace;              /* +0x118 the ms a walk takes per unit */
    uint32   field_11c;           /* +0x11c a float (its bits) by type: 0.004 by default
                                     (enemy_setup_type) */
    int32    field_120;             /* +0x120 cleared by enemy_reset_states */
    int32    hitCooldown;           /* +0x124 GUESS: name; ms a full hit keeps it from being hit again:
                                     2500, 1500 for types 2 and 5 (enemy_setup_type) */
    int32    hitCooldownLeft;       /* +0x128 the cool-down left (enemy_update subtracts the elapsed time);
                                     no hit lands while above 0 */
    int32    field_12c;             /* +0x12c another countdown */
    int32    field_130;             /* +0x130 */
    LevelObject *field_134;       /* +0x134 type 1: the object 0x3D8F67C0 (enemy_setup_type) */
    int32    actionSteps[8];        /* +0x138 the step of each of its action sequences: 0x65 first, 0x66 next
                                     (+0x138 used by enemy_end_attack, +0x13c by enemy_attack_step); GUESS:
                                     names */
    uint8  unknown_158[0x04];
    int32    lungeUntil;            /* +0x15c GUESS: names (enemy_lunge); the time (ms) its step
                                     ends */
    int32    actionUntil[2];        /* +0x160 GUESS: names; the time (ms) the step of actionSteps[0] / [1]
                                     ends (enemy_end_attack) */
    int32    leapUntil;             /* +0x168 GUESS: name; the time (ms) the step of actionSteps[3] ends
                                     (enemy_leap_attack) */
    int32    attackUntil;           /* +0x16c GUESS: name; the time (ms) the step of actionSteps[2] ends
                                     (enemy_swing_attack, enemy_near_attack) */
    int32    effectUntil;           /* +0x170 GUESS: name; the time (ms) its hurt animation ends
                                     (enemy_hurt_step) */
    int32    dyingUntil;            /* +0x174 GUESS: name; the time (ms) the effect of a dying enemy ends
                                     (enemy_dying_step, types other than 1) */
    int32    actionAnimations[3];   /* +0x178 animations of its action sequences (enemy_setup_type): [0]
                                     loops after one, [2] the attack's (enemy_end_attack) */
    uint32   leapStart[3];        /* +0x184 GUESS: name; floats (their bits): its model's position when
                                     the leap starts (enemy_leap_attack) */
    uint32   lungeStart[3];       /* +0x190 floats (their bits): its model's position when the lunge
                                     starts */
    int32  (*field_19c)(struct Enemy *enemy, int32 now);   /* +0x19c alive, mode 2 and field_130 == 0:
                                     between its turns (GUESS: the waiting behaviour) */
    int32  (*field_1a0)(struct Enemy *enemy, int32 now);   /* +0x1a0 alive, otherwise: during its turn
                                     (mode 3; GUESS: the attacking behaviour) */
    uint32   hopScripts[10];      /* +0x1a4 GUESS: names (enemy_hop_away). The spots' level object names
                                     (hashes, game_find_object): the object whose script runs on landing */
    uint32   hopSpots[10][3];     /* +0x1cc floats (their bits): the spots it hops between, those objects'
                                     positions (enemy_setup_type) */
    uint32   hopSpeed[3];         /* +0x244 floats (their bits): the spot it hops to, then the way
                                     there per ms */
    int32    hopSpot;               /* +0x250 the spot it hops to */
    uint32   hopStart[3];         /* +0x254 floats (their bits): where the hop starts */
    int32    hopDuration;           /* +0x260 ms */
    int32    hopStartTime;          /* +0x264 the time (ms) the hop started */
    int32    hopLastStep;           /* +0x268 the time (ms) of its last step */
    uint8  unknown_26c[0x04];
    int32    field_270;             /* +0x270 1 at creation */
    int32    field_274;             /* +0x274 ms by type: 1000 by default (enemy_setup_type) */
    int32    field_278;             /* +0x278 when set, enemy_spawn moves its object back to
                                     startPosition */
    uint32   field_27c;           /* +0x27c a float (its bits) by type, 0 by default */
} Enemy;                          /* 0x280 bytes */

typedef struct CombatRegion {
    uint8  kind;                  /* +0x000 4 (LevelObject.kind) */
    uint8  unknown_001[0x03];
    LevelObject *parent;          /* +0x004 LevelObject.parent */
    ISwerveObject *node;          /* +0x008 its scene node (LevelObject.node); the setup
                                     reads its parameters from it */
    uint32 nameId;                /* +0x00c LevelObject.nameId; passed with message 0x11E3EE3E
                                     (combat_region_update) */
    uint8  unknown_10[0x74];
    struct KHApp *app;            /* +0x084 */
    uint8  unknown_88[0x88];
    int32    active;                /* +0x110 0 at creation; GUESS: the player is in its area */
    ItemDrops *itemDrops;         /* +0x114 its item drops (item_drops_create; updated by
                                     item_drops_update) */
    uint32 enemyMaximumHealth;    /* +0x118 a float (its bits); level data, default 5.0 */
    uint32 field_11c;             /* +0x11c a float (its bits); level data, default 1.0: the damage its
                                     enemies' hits deal (enemy_hit_player_if_near) */
    int32    field_120;             /* +0x120 level data; below 5 the item drops get 1.0, else 2.0 */
    int32    waves;                 /* +0x124 level data */
    int32    enemiesPerWave;        /* +0x128 level data */
    int32    enemyCount;            /* +0x12c enemy objects: 2 for type 1, else 1; at most enemiesPerWave */
    int32    state;                 /* +0x130 1 at creation; 1 waiting, 2 fighting, 3 the player left during a wave (GUESS) */
    int32    wavesLeft;             /* +0x134 */
    int32    enemiesLeftInWave;     /* +0x138 combat_region_take_one takes them one by one */
    int32    turnPhase;             /* +0x13c GUESS: name; 1 between its enemies' turns (at creation, and
                                     when state 2 ends), 2 during one (combat_region_update_turns) */
    int32    turnTime;              /* +0x140 GUESS: name; when the phase ends (ms): a turn lasts 5 s + 1 s
                                     per health point; 0 at creation */
    uint8  unknown_144[0x04];
    int32    field_148;             /* +0x148 1 at creation; when set, each enemy's vtable slots 0 and +0xc
                                     run once */
    Enemy **enemies;              /* +0x14c enemyCount of them */
    int32    turnEnemy;             /* +0x150 GUESS: name; the index of the enemy whose turn it is; 0 at
                                     creation */
    int32    attackToken;           /* +0x154 0 at creation; 1 while one of its enemies holds it
                                     (combat_region_take_attack_token / _release_attack_token) */
} CombatRegion;                   /* 0x158 bytes */

/* ---- Boss combat regions (GUESS: the hitsphere reading and the function names) ---------------------
 * A "BossCombatRegion" level object (kind 5; boss_combat_region_setup starts with the base setup
 * level_object_setup, as combat_region_setup does), whose boss is a set of hitspheres: scene entities
 * named in the level data, each with a radius. Every frame (boss_combat_region_update) the nearest
 * hitsphere whose radius holds the player (a 3D distance, vector_length3) becomes the game's current
 * target, and a player attack hits it (boss_combat_region_hit_target). The first hitsphere's field_14 is
 * shown in the HUD (GUESS: the boss's health). */
struct BossCombatRegion;

/* The hitsphere class's vtable (VTABLE_00101650 in kh_mod.h; GUESS: names). */
typedef struct HitsphereVtbl {
    void   (*reset)(void *self); /* +0x00 slot 0, hitsphere_reset: reads its parameters from the node */
    void   (*update)(void *self,int32 now,int32 elapsed);             /* +0x04 slot 1, hitsphere_update */
    void   (*takeHit)(void *self,uint32 damage,uint32 x,uint32 y,uint32 z,int32 playerState);
                                                                          /* +0x08 slot 2, hitsphere_take_hit */
} HitsphereVtbl;

typedef struct Hitsphere {
    const HitsphereVtbl *vtable;  /* +0x00 0x00101650; slots hold self-relative offsets: +4 update,
                                     +8 take a hit (damage, x, y, z, player state) */
    int32    entity;                /* +0x04 the scene entity it follows */
    uint32 radius;                /* +0x08 a float (its bits); not set by hitsphere_create */
    uint32 field_0c;              /* +0x0c a float (its bits); 1.0 by default, user parameter 0x3D9EB884
                                     (hitsphere_reset) */
    uint32 field_10;              /* +0x10 a float (its bits); 1.0 by default, user parameter 0x3CCB2BC1 */
    uint32 field_14;              /* +0x14 a float (its bits); the first hitsphere's is shown in the HUD
                                     (KHApp.hud targetHealth, targetMaximumHealth) */
    uint32 field_18;              /* +0x18 a float (its bits); user parameter 0x13ADA166 */
    LevelObject *target;          /* +0x1c GUESS: name; the object its text parameter 0x0AFEF300
                                     names, else its entity (hitsphere_reset) */
    struct KHApp *app;            /* +0x20 GetAppInstance() at creation */
    struct BossCombatRegion *owner; /* +0x24 */
    uint32   playerPoint[3];      /* +0x28 GUESS: name; floats (their bits): the point near the player it
                                     aims at, set every update (hitsphere_get_player_point) */
    uint32   position[3];         /* +0x34 GUESS: name; floats (their bits): its entity's position, read
                                     every update (level_object_get_position) */
    uint8  unknown_40[0x04];
    int32    field_44;              /* +0x44 0 at creation */
    int32    secondary;             /* +0x48 set on every hitsphere but the first */
    int32    animation;             /* +0x4c GUESS: name; the animation it plays (hitsphere_play_animation), -1
                                     none */
    int32    nearAnimation;         /* +0x50 GUESS: name; hitsphere_react's animation for a player
                                     within 5.0, -1 none */
    int32    farAnimation;          /* +0x54 GUESS: name; its animation for a farther player, -1 none */
    int32    randomAnimation;       /* +0x58 GUESS: name; played instead on half of the hits, -1 none */
    int32    animations[9];         /* +0x5c more animations, by user id (hitsphere_reset): 0x22FC52E2,
                                     0x063765F8, 0x2B8AB074, 0x31C58CC3, 0x27BD4923, 0x301CA7B2,
                                     0x384A929A, 0x139B6934, 0x3F185CDD */
    int32    field_80;              /* +0x80 0 at creation */
    int32    field_84;              /* +0x84 user parameter 0x3F01176F (hitsphere_reset), 0 by default */
    int32    field_88;              /* +0x88 the first hitsphere's field_84, copied at its reset */
    int32    field_8c;              /* +0x8c user parameter 0x3D388F5A */
    int32    field_90;              /* +0x90 GUESS: the idles left before it moves on (hitsphere_update):
                                     field_8c at each idle's start */
    int32    field_94;              /* +0x94 user parameter 0x01337FE6, -1 by default */
    int32    field_98;              /* +0x98 0 at reset */
    int32    field_9c;              /* +0x9c user parameter 0x2345879A, -1 by default */
    int32    field_a0;              /* +0xa0 -1 at reset */
    int32    rotToCharacter;        /* +0xa4 0 at creation; its node's tags (node_has_tag, */
    int32    doHitBoss;             /* +0xa8 hitsphere_reset): "rotToCharacter" (or "switchTargets"), */
    int32    doMagicHitBoss;        /* +0xac "doHitBoss", "doMagicHitBoss", */
    int32    switchTargets;         /* +0xb0 "switchTargets" */
    int32    field_b4;              /* +0xb4 0 at reset */
    int32    noBallsOnHit;          /* +0xb8 "noBallsOnHit": no item drops on a hit */
    int32    noBallsOnMagic;        /* +0xbc "noBallsOnMagic": none on a spell */
    int32    dropSignX;             /* +0xc0 its item drops (item_drops_spawn): the sides (user */
    int32    dropSignY;             /* +0xc4 parameters '0kRY', 0x39E539EA; 0 at creation), */
    uint32 dropSpread;            /* +0xc8 floats (their bits): the spread (0x3975D3E2; 3.0), */
    uint32 dropMinimum;           /* +0xcc the least offset (0x143E4B90; 0.3), */
    uint32 dropHeadingOffset;     /* +0xd0 the heading offset (0x1D6B0C6A; 0) */
} Hitsphere;                      /* 0xd4 bytes */

typedef struct BossCombatRegion {
    uint8  kind;                  /* +0x000 5 (LevelObject.kind) */
    uint8  unknown_001[0x03];
    LevelObject *parent;          /* +0x004 LevelObject.parent */
    int32    node;                  /* +0x008 its scene node, an ISwerveObject (LevelObject.node) */
    uint32 nameId;                /* +0x00c LevelObject.nameId */
    uint8  unknown_10[0x74];
    struct KHApp *app;            /* +0x084 */
    uint8  unknown_88[0x88];
    int32    active;                /* +0x110 0 at creation; GUESS: the player is in its area
                                     (boss_combat_region_update) */
    ItemDrops *itemDrops;         /* +0x114 its item drops (updated by item_drops_update) */
    struct LevelObject **markers; /* +0x118 GUESS: name; the level objects named in its level data (one per
                                     line; markerCount of them): the boss aims at a visible one
                                     (boss_combat_region_pick_marker) */
    int32    extraEntity;           /* +0x11c one more scene entity (id 0x2E583064): it can be targeted within
                                     3.0, and a hit hides it and clears its +0x34 (targetable) */
    Hitsphere **hitspheres;       /* +0x120 */
    uint32 field_124;             /* +0x124 a float (its bits), 1.0 at creation */
    int32    hitsphereCount;        /* +0x128 */
    int32    markerCount;           /* +0x12c how many markers it has */
    int32    field_130;             /* +0x130 1 at creation; when set, boss_combat_region_update runs each
                                     hitsphere's vtable slot 0 and fills the HUD from the first one, then
                                     clears it */
    uint8  unknown_134[0x04];
    int32   *visibleMarkers;        /* +0x138 GUESS: name; markerCount words: the indexes of the visible
                                     markers (boss_combat_region_pick_marker) */
} BossCombatRegion;               /* 0x13c bytes */

#endif /* KH_TYPES_H */
