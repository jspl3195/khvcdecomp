/*
 * kh_mod.hpp - kh.mod (applet 0x01026191) as C++: the classes of the game and the applet.
 *
 * Generated from the C listing (kh_mod.c, kh_mod.h, kh_types.h) by the conversion described in README.md.
 * Every class keeps the layout of the object in the binary (layout_check.cpp holds the sizes and offsets);
 * the methods' comments are the listing's and name the functions by their C names (NAMES.md maps them).
 */
#ifndef KH_MOD_HPP
#define KH_MOD_HPP

#include "../brew/brew.hpp"
#include "../brew/swerve.hpp"
#include "../rt/rt.hpp"
#include "kh_data.hpp"

struct UIElement;
struct MenuItem;
struct TextLine;
struct TextBox;
struct Screen;
struct Hud;
struct Hitsphere;
struct Enemy;
struct LevelObject;
struct MotionEntity;
struct Camera;
struct Character;
struct CombatRegion;
struct BossCombatRegion;
struct Game;
struct ScreenStack;
struct WebRequest;
struct ScriptCommand;
struct ScriptSequence;
struct ItemDrops;
struct Progress;
struct Animations;
struct CollisionShape;
struct TextStyle;
struct Intro;
struct TextTable;
struct UIList;
struct SoundSet;
struct SoundEntry;
struct AppContext;
struct KHApp;

typedef struct KeyOption {
    KeyOption *previous;   /* +0x00 */
    KeyOption *next;       /* +0x04 */
    int32    label;                 /* +0x08 the text shown for it: 0x1484CCBF "undefined", -1000..-1011
                                     the keys 0..9, *, # (GUESS: glyph ids) */
    int32    keyCode;               /* +0x0C AVK_UNDEFINED, AVK_0..AVK_9, AVK_STAR or AVK_POUND */
} KeyOption;                      /* 0x10 bytes; the Controls screen links 13 of them in a ring */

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

typedef void (*WebRequestListener)(int32 context,int32 event,int32 value,int32 detail,int32 extra);

struct UIElement {
    UIElement(int16 x, int16 y, int16 width, int16 height, int32 *owner);   /* ui_element_create, 0x0010C168 */

    virtual ~UIElement();   /* ui_element_destroy, 0x00105DE4 */

    virtual void update(int32 now, int32 elapsed);   /* ui_element_update_nothing, 0x00106FAC */
    virtual int32 handleKey(int32 eventCode, int32 keyCode, int32 keyParameter);   /* ui_element_handle_key_nothing, 0x00108734 */
    virtual void drawOverChildren(IDisplay *display, IGraphics *graphics);   /* ui_element_draw_over_children_nothing, 0x001077CC */
    virtual void draw(IDisplay *display, IGraphics *graphics);   /* ui_element_draw_nothing, 0x00106FA8 */
    virtual uint32 getPrimaryColor();   /* ui_element_get_primary_color, 0x0010807C */
    virtual uint32 getSecondaryColor();   /* ui_element_get_secondary_color, 0x00108048 */
    virtual uint32 getBorderColor();   /* ui_element_get_border_color, 0x00107F58 */

    int32 addChild(UIElement *child, int32 id);   /* ui_element_add_child, 0x001054D8 */
    void drawBox(int32 mode, IDisplay *display, IGraphics *graphics, AEERect *rect, uint32 lineColour, uint32 fillColour, int16 cut);   /* ui_element_draw_box, 0x00107ADC */
    int32 render();   /* ui_element_draw, 0x00107D24 */
    int32 findChild(int32 id);   /* ui_element_find_child, 0x00107EC4 */
    void moveBy(int16 dy);   /* ui_element_move_by, 0x00108840 */
    int32 removeChild(int32 id, int32 destroy);   /* ui_element_remove_child, 0x00109308 */

    uint8 visible;                 /* +0x04 drawn only when set (ui_element_draw); 1 from
                                         ui_element_create */
    uint8 unknown_005[0x3];        /* +0x005 */
    AEERect *rect;                 /* +0x08 its rectangle (allocated by ui_element_create) */
    int32 id;                      /* +0x0c its id among its parent's children (ui_element_add_child) */
    uint32 primaryColor;           /* +0x10 set by ui_element_handle_key for each type and state; -1: the
                                         parent's (ui_element_get_primary_color) */
    uint32 secondaryColor;         /* +0x14 the fill of its background; -1: the parent's
                                         (ui_element_get_secondary_color) */
    uint32 borderColor;            /* +0x18 the outline of its background; -1: the parent's
                                         (ui_element_get_border_color) */
    uint8 hasBackground;           /* +0x1c ui_element_draw paints its rectangle (secondary fill, border
                                         outline) */
    uint8 unknown_01d[0x3];        /* +0x01d */
    int32 *owner;                  /* +0x20 the menu (screen) it belongs to; screen_stack_handle_event
                                           handles its events */
    UIList *children;              /* +0x24 its children, by id (ui_element_find_child) */
    int32 nextAutomaticId;         /* +0x28 counts down from 0: the ids -1, -2, ... given to children
                                         added without an id (or with one already in use) */
    UIElement *parent;             /* +0x2c the element it was added to */
};

struct MenuItem : public UIElement {
    MenuItem(int32 x, int32 y, int32 width, int32 height, int32 *owner, int32 type, int32 selectEvent, uint8 enabled);   /* menu_item_create, 0x0010BBA0 */

    virtual ~MenuItem();   /* menu_item_destroy, 0x00105D7C */

    virtual int32 handleKey(int32 eventCode, int32 keyCode, int32 keyParameter);   /* ui_element_handle_key, 0x00108524 */
    virtual void drawOverChildren(IDisplay *display, IGraphics *graphics);   /* menu_item_draw_over_children, 0x00107230 */
    virtual void draw(IDisplay *display, IGraphics *graphics);   /* menu_item_draw, 0x00106BD4 */

    int32 setFocus(Screen *screen);   /* ui_element_set_focus, 0x00105224 */
    int32 setKeyTarget(int32 keyCode, UIElement *target);   /* ui_element_set_key_target, 0x001056EC */
    void keyPickerRestoreOriginal();   /* key_picker_restore_original, 0x001056F4 */
    IImage *loadImage(const char *fileName);   /* ui_element_load_image, 0x00109750 */
    void keyPickerSetup(KeyOption *options, int32 *setting, int32 index);   /* key_picker_setup, 0x001098D8 */

    TextLine *label;               /* +0x30 the text element that shows its caption or current value
                                         (menu_item_create, menu_add_buttons) */
    int32 type;                    /* +0x34 MENU_ITEM_* (kh_mod.h): 2..0xc; 8 = key picker */
    int32 selectEvent;             /* +0x38 the event sent to the owner when SELECT is pressed */
    KeyOption *options;            /* +0x3c key picker: the ring of options */
    KeyOption *selectedOption;     /* +0x40 key picker: the option shown */
    int32 *setting;                /* +0x44 key picker: the setting it edits (a key code) */
    int32 index;                   /* +0x48 key picker: its row (0..6), passed to key_picker_unbind_duplicates on UP / DOWN */
    uint8 enabled;                 /* +0x4c GUESS: meaning; a key picker with 0 is drawn all white */
    uint8 unknown_04d[0x3];        /* +0x04d */
    ITextCtl *listener;            /* +0x50 a BREW control (GUESS: an ITextCtl, class 0x01003009) that
                                         gets the keys the element does not handle itself */
    int32 progressValue;           /* +0x54 the download progress bar (type 0xb): how far it is; 0 at
                                         creation; drawn as width * value / maximum
                                         (menu_item_draw_over_children) */
    int32 progressMaximum;         /* +0x58 the progress bar's maximum; 0 at creation */
    uint32 flags;                  /* +0x5c bit 1: it has the focus (ui_element_set_focus), so it keeps its
                                         highlight colours (ui_element_handle_key) */
    UIList *keyMap;                /* +0x60 searched with the key code by list_find_entry */
    Screen *screen;                /* +0x64 the screen it has (or last had) the focus on
                                         (ui_element_set_focus); its key map moves the focus there */
    int32 originalKeyCode;         /* +0x68 key picker: the setting's value when it was set up */
    IImage *image;                 /* +0x6c picture item (type 0xc): its image (ui_element_load_image),
                                         drawn centred (menu_item_draw), released by menu_item_destroy; the
                                         menu items are 0x70 bytes (menu_item_create) */
};

struct TextLine : public UIElement {
    TextLine(int32 x, int32 y, int32 width, int32 height, int32 *owner, int32 textId, uint32 alignment);   /* text_line_create, 0x0010B650 */

    virtual ~TextLine();   /* text_line_destroy, 0x00105D48 */

    virtual void draw(IDisplay *display, IGraphics *graphics);   /* text_line_draw, 0x00106A94 */

    void setText(AECHAR *text);   /* text_line_set_text, 0x00109F48 */
    void setTextId(int32 textId);   /* text_line_set_text_id, 0x00109FF8 */

    int32 textWidth;               /* +0x30 the text's width in its font */
    int32 height;                  /* +0x34 the font's ascent + descent */
    AECHAR *text;                  /* +0x38 */
    uint16 font;                   /* +0x3c AEE_FONT_NORMAL */
    uint8 unknown_03e[0x2];        /* +0x03e */
    uint32 alignment;              /* +0x40 bits 4 left, 2 right, else centred; 0x20 top, 0x10 bottom, else
                                         in the middle */
    int32 textX;                   /* +0x44 where text_line_draw last drew it */
    int32 textY;                   /* +0x48 */
};

struct TextBox : public UIElement {
    TextBox(int32 x, int32 y, int32 width, int32 height, int32 *owner, TextStyle *style);   /* text_box_create, 0x0010B2DC */

    virtual ~TextBox();   /* text_box_destroy, 0x00105C98 */

    virtual int32 handleKey(int32 eventCode, int32 keyCode, int32 keyParameter);   /* text_box_handle_key, 0x001084E4 */
    virtual void drawOverChildren(IDisplay *display, IGraphics *graphics);   /* text_box_draw_scroll_bar, 0x00106FB0 */
    virtual void draw(IDisplay *display, IGraphics *graphics);   /* text_box_draw, 0x0010673C */

    int32 getContentHeight();   /* text_box_get_content_height, 0x00107F88 */
    int32 scrollDown();   /* text_box_scroll_down, 0x00108E8C */
    int32 scrollUp();   /* text_box_scroll_up, 0x00108ED8 */
    void setTail(int32 x, int32 y);   /* text_box_set_tail, 0x0010955C */
    int32 setText(AECHAR *text, int32 narrow);   /* text_box_set_text, 0x00109B4C */
    void setTextId(int32 textId);   /* text_box_set_text_id, 0x00109F00 */
    TextBox *layout();   /* text_box_layout, 0x0010A214 */

    UIList *lines;                 /* +0x30 its text lines, by position */
    TextStyle *style;              /* +0x34 */
    int32 firstLine;               /* +0x38 the first line shown */
    int32 visibleLines;            /* +0x3c how many fit; -1 until text_box_set_text works it out */
    AEETriangle *tail;             /* +0x40 a speech bubble's tail: its tip and a base on one side
                                         (text_box_set_tail), drawn under a type 0 box; freed with the box */
    uint8 scrollable;              /* +0x44 a type 5 style with more lines than fit: a scroll bar */
    uint8 unknown_045[0x3];        /* +0x045 */
    TextLine *moreLine;            /* +0x48 the "more" mark shown when lines follow (text_box_layout) */
    int32 framed;                  /* +0x4c a style of type 1, 2 or 3 */
};

struct Screen : public UIElement {
    Screen(ScreenStack *stack, uint8 framed);   /* screen_create, 0x0010BD7C */

    virtual ~Screen();   /* screen_destroy, 0x00105DC8 */

    virtual int32 handleKey(int32 eventCode, int32 keyCode, int32 keyParameter);   /* screen_handle_key_nothing, 0x0010872C */
    virtual void draw(IDisplay *display, IGraphics *graphics);   /* screen_draw, 0x00106E44 */
    virtual void resume();   /* screen_resume_nothing, 0x001052DC */

    int32 dispatchKey(int32 eventCode, int32 keyCode, int32 keyParameter);   /* screen_handle_key, 0x0010873C */
    void setSoftKey(int32 slot, int32 textId, int32 selectEvent);   /* screen_set_soft_key, 0x00109A10 */
    void clear();   /* screen_clear, 0x0010EA00 */

    UIElement *focus;              /* +0x30 the element with the focus (ui_element_set_focus sets it) */
    UIElement * *softKeys;         /* +0x34 its first and second soft key entries (8 bytes); their selectEvent
                                         is sent when the player's soft key is pressed */
    uint8 framed;                  /* +0x38 screen_create's third argument; set: the draw method
                                         screen_draw paints a window frame (COLOR_PURPLE_GREY, then
                                         COLOR_GREY_LILAC, then frameFillColor inside) */
    uint8 unknown_039[0x3];        /* +0x039 */
    int32 kind;                    /* +0x3c GUESS: name; SCREEN_* (kh_mod.h): SCREEN_PLAIN from
                                         screen_create, set by the menus and hud_create */
    uint32 frameFillColor;         /* +0x40 GUESS: name; the window's colour (screen_draw),
                                         COLOR_PALE_LAVENDER at creation */
    KHApp *app;                    /* +0x44 the stack's app */
};

struct Hud : public Screen {
    Hud(ScreenStack *stack);   /* hud_create, 0x0010AA8C */

    virtual ~Hud();   /* hud_destroy, 0x00105C5C */

    virtual int32 handleKey(int32 eventCode, int32 keyCode, int32 keyParameter);   /* hud_handle_key, 0x00108414 */
    virtual void draw(IDisplay *display, IGraphics *graphics);   /* hud_draw, 0x00106398 */
    virtual void resume();   /* hud_resume, 0x001051D4 */

    int32 showText(AECHAR *text, int32 left, int32 top, int32 right, int32 bottom, int32 tailX, int32 tailY, int32 slot);   /* hud_show_text, 0x001052E0 */
    void showScrollingText(AECHAR *text, int32 slot);   /* hud_show_scrolling_text, 0x00105538 */
    int32 showLoading(uint32 color);   /* hud_show_loading, 0x001056D0 */
    void drawGauge(IGraphics *graphics, int32 side, int32 value, int32 maximum, int32 fullScale, int32 lowThreshold);   /* hud_draw_gauge, 0x001077D0 */
    void removeText(int32 slot);   /* hud_remove_text, 0x001092C0 */
    void hideLoading();   /* hud_hide_loading, 0x00109368 */
    void setCinematic(int32 cinematic);   /* hud_set_cinematic, 0x00109940 */

    uint8 showMagicPoints;         /* +0x48 GUESS: name; 1 at creation: hud_draw draws the MP as five
                                         pips */
    uint8 showPlayerGauge;         /* +0x49 1 at creation: the player's health gauge (hud_draw_gauge,
                                         right) */
    uint8 showTargetGauge;         /* +0x4a 0 at creation: the target's health gauge (hud_draw_gauge,
                                         left) */
    uint8 unknown_04b[0x1];        /* +0x04b */
    int32 targetHealth;            /* +0x4c the target's health (an enemy's or a boss hitsphere's), set when
                                         it is hit */
    int32 targetMaximumHealth;     /* +0x50 its gauge is drawn only when above 0 */
    int32 targetLowHealth;         /* +0x54 below it the target's gauge blinks red; Progress.lowHealth at
                                         creation */
    TextBox *texts[5];             /* +0x58 GUESS: names; the script's texts by slot (hud_show_text; slot
                                         0 a speech bubble), removed by hud_remove_text */
    int32 scrolling[5];            /* +0x6c set by hud_show_scrolling_text */
    int32 leaving[5];              /* +0x80 GUESS: name; 1 while the text scrolls out (slot 3 when its
                                         messageTime runs out; hud_draw) */
    float scrollSpeeds[5];         /* +0x94 floats (their bits): content height / 500.0 */
    float scrollPositions[5];      /* +0xa8 floats (their bits): the box's top */
    int32 messageTime;             /* +0xbc GUESS: name; ms a status message stays (2000) */
    int32 cinematic;               /* +0xc0 GUESS: name; the script's setScreenMode (hud_set_cinematic): no
                                         gauges while set (hud_draw); the timer tick tests it for 1 */
    uint8 unknown_0c4[0x8];        /* +0x0c4 */
    int32 blinkTime;               /* +0xcc GUESS: name; aee_GetUpTimeMS at creation, +350 at each flip of
                                         blinkOn */
    uint8 keyPressed;              /* +0xd0 GUESS: name; 0 at creation, 1 once its key handler
                                         (hud_handle_key) has run; while 0, its resume method (hud_resume)
                                         ends the status message state (KHApp.field_cc 5) */
    uint8 blinkOn;                 /* +0xd1 GUESS: name; 1 at creation, flipped every 350 ms (hud_draw):
                                         a gauge below its low threshold is drawn only while set */
    uint8 unknown_0d2[0x2];        /* +0x0d2 */
    IImage *playerIcon;            /* +0xd4 kh.bar 5001: a 14x14 silver disc with a white heart, in the
                                         player's gauge */
    IImage *targetIcon;            /* +0xd8 kh.bar 5002: a 14x14 black disc with yellow eyes (a Heartless),
                                         in the target's gauge */
    UIElement *loadingText;        /* +0xdc GUESS: name; child 900 (text 0x254DA109), hidden until
                                         hud_show_loading */
    uint32 savedColor;             /* +0xe0 the primary colour from before hud_show_loading */
};

struct Hitsphere {
    Hitsphere(int32 entity, BossCombatRegion *owner, int32 secondary);   /* hitsphere_create, 0x0010A528 */

    virtual ~Hitsphere();   /* hitsphere_destroy, 0x0010C2A8 */

    virtual void reset();   /* hitsphere_reset, 0x00114C00 */
    virtual void update(int32 now, int32 elapsed);   /* hitsphere_update, 0x00121C6C */
    virtual void takeHit(float damage, float x, float y, uint32 z, int32 playerState);   /* hitsphere_take_hit, 0x0010F4D0 */

    float planarDistanceSquared(float x1, float y1, float z1, float x2, float y2);   /* planar_distance_squared, 0x0010FFDC */
    void getPlayerPoint(float *point);   /* hitsphere_get_player_point, 0x00113490 */
    void playAnimation(int32 index, int32 loop);   /* hitsphere_play_animation, 0x0011CBC4 */
    void react();   /* hitsphere_react, 0x0011CEAC */

    int32 entity;                  /* +0x04 the scene entity it follows */
    float radius;                  /* +0x08 a float (its bits); not set by hitsphere_create */
    float field_0c;                /* +0x0c a float (its bits); 1.0 by default, user parameter 0x3D9EB884
                                         (hitsphere_reset) */
    float field_10;                /* +0x10 a float (its bits); 1.0 by default, user parameter 0x3CCB2BC1 */
    float field_14;                /* +0x14 a float (its bits); the first hitsphere's is shown in the HUD
                                         (KHApp.hud targetHealth, targetMaximumHealth) */
    float field_18;                /* +0x18 a float (its bits); user parameter 0x13ADA166 */
    LevelObject *target;           /* +0x1c GUESS: name; the object its text parameter 0x0AFEF300
                                         names, else its entity (hitsphere_reset) */
    KHApp *app;                    /* +0x20 GetAppInstance() at creation */
    BossCombatRegion *owner;       /* +0x24 */
    float playerPoint[3];          /* +0x28 GUESS: name; floats (their bits): the point near the player it
                                         aims at, set every update (hitsphere_get_player_point) */
    float position[3];             /* +0x34 GUESS: name; floats (their bits): its entity's position, read
                                         every update (level_object_get_position) */
    uint8 unknown_040[0x4];        /* +0x040 */
    int32 field_44;                /* +0x44 0 at creation */
    int32 secondary;               /* +0x48 set on every hitsphere but the first */
    int32 animation;               /* +0x4c GUESS: name; the animation it plays (hitsphere_play_animation), -1
                                         none */
    int32 nearAnimation;           /* +0x50 GUESS: name; hitsphere_react's animation for a player
                                         within 5.0, -1 none */
    int32 farAnimation;            /* +0x54 GUESS: name; its animation for a farther player, -1 none */
    int32 randomAnimation;         /* +0x58 GUESS: name; played instead on half of the hits, -1 none */
    int32 animations[9];           /* +0x5c more animations, by user id (hitsphere_reset): 0x22FC52E2,
                                         0x063765F8, 0x2B8AB074, 0x31C58CC3, 0x27BD4923, 0x301CA7B2,
                                         0x384A929A, 0x139B6934, 0x3F185CDD */
    int32 field_80;                /* +0x80 0 at creation */
    int32 field_84;                /* +0x84 user parameter 0x3F01176F (hitsphere_reset), 0 by default */
    int32 field_88;                /* +0x88 the first hitsphere's field_84, copied at its reset */
    int32 field_8c;                /* +0x8c user parameter 0x3D388F5A */
    int32 field_90;                /* +0x90 GUESS: the idles left before it moves on (hitsphere_update):
                                         field_8c at each idle's start */
    int32 field_94;                /* +0x94 user parameter 0x01337FE6, -1 by default */
    int32 field_98;                /* +0x98 0 at reset */
    int32 field_9c;                /* +0x9c user parameter 0x2345879A, -1 by default */
    int32 field_a0;                /* +0xa0 -1 at reset */
    int32 rotToCharacter;          /* +0xa4 0 at creation; its node's tags (node_has_tag, */
    int32 doHitBoss;               /* +0xa8 hitsphere_reset): "rotToCharacter" (or "switchTargets"), */
    int32 doMagicHitBoss;          /* +0xac "doHitBoss", "doMagicHitBoss", */
    int32 switchTargets;           /* +0xb0 "switchTargets" */
    int32 field_b4;                /* +0xb4 0 at reset */
    int32 noBallsOnHit;            /* +0xb8 "noBallsOnHit": no item drops on a hit */
    int32 noBallsOnMagic;          /* +0xbc "noBallsOnMagic": none on a spell */
    int32 dropSignX;               /* +0xc0 its item drops (item_drops_spawn): the sides (user */
    int32 dropSignY;               /* +0xc4 parameters '0kRY', 0x39E539EA; 0 at creation), */
    float dropSpread;              /* +0xc8 floats (their bits): the spread (0x3975D3E2; 3.0), */
    float dropMinimum;             /* +0xcc the least offset (0x143E4B90; 0.3), */
    float dropHeadingOffset;       /* +0xd0 the heading offset (0x1D6B0C6A; 0) */
};

struct Enemy {
    Enemy(int32 number, CombatRegion *region, int32 type);   /* enemy_create, 0x0010B230 */

    virtual ~Enemy();   /* enemy_destroy, 0x0010C720 */

    virtual void reset();   /* enemy_setup_type, 0x001174AC */
    virtual void update(int32 now, int32 elapsed);   /* enemy_update, 0x00122954 */
    virtual void enterMode1();   /* enemy_enter_mode_1, 0x0011F624 */
    virtual void enterMode2();   /* enemy_enter_mode_2, 0x0011F26C */
    virtual void enterMode3();   /* enemy_enter_mode_3, 0x0011F260 */
    virtual float takeHit(int32 targetNumber, float damage, float x, float y, uint32 z, int32 playerState);   /* enemy_take_hit, 0x0010F2E8 */
    virtual float getHealth();   /* enemy_get_health, 0x001136C0 */
    virtual int32 isWaiting();   /* enemy_is_waiting, 0x00119AF4 */

    int32 leapAttack(int32 now);   /* enemy_leap_attack, 0x0010D56C */
    int32 swingAttack(int32 now);   /* enemy_swing_attack, 0x0010D7C4 */
    int32 nearAttack(int32 now);   /* enemy_near_attack, 0x0010D95C */
    int32 endAttack(int32 now);   /* enemy_end_attack, 0x0010EB74 */
    int32 dyingStep(int32 now);   /* enemy_dying_step, 0x0010F058 */
    int32 wait(int32 now, int32 duration);   /* enemy_wait, 0x0010FA50 */
    float planarDistanceSquared2(float x1, float y1, float z1, float x2, float y2);   /* planar_distance_squared_2, 0x00110030 */
    int32 fitWalk();   /* enemy_fit_walk, 0x00112E84 */
    void getPlayerPoint(float *point);   /* enemy_get_player_point, 0x00113524 */
    void hitPlayerIfNear(float reach);   /* enemy_hit_player_if_near, 0x00114A1C */
    int32 lunge(int32 now);   /* enemy_lunge, 0x0011ABC4 */
    void roam(int32 now, float walkRange);   /* enemy_roam, 0x0011C330 */
    int32 closeIn(int32 now, float reach);   /* enemy_close_in, 0x0011C860 */
    void playAnimation(int32 index, int32 loop);   /* enemy_play_animation, 0x0011CC14 */
    void resetStates();   /* enemy_reset_states, 0x0011DE70 */
    int32 spawn();   /* enemy_spawn, 0x0011DEDC */
    int32 lungeAttack(int32 now);   /* enemy_lunge_attack, 0x0011E250 */
    int32 attack(int32 now);   /* enemy_attack, 0x0011E300 */
    int32 attackStep(int32 now);   /* enemy_attack_step, 0x0011EC28 */
    void swapModel(int32 attacking);   /* enemy_swap_model, 0x0011F7D4 */
    void setTarget(int32 how);   /* enemy_set_target, 0x00120024 */
    int32 hurtStep(int32 now);   /* enemy_hurt_step, 0x0012059C */

    static int32 hopperTurn(Enemy *enemy, int32 now);   /* enemy_hopper_turn, 0x0011D28C */
    static int32 turn(Enemy *enemy, int32 now);   /* enemy_turn, 0x0011D3EC */
    static void hopAway(Enemy *enemy, int32 now);   /* enemy_hop_away, 0x0011D6CC */
    static int32 betweenTurns(Enemy *enemy, int32 now);   /* enemy_between_turns, 0x0011DAAC */

    float playerPoint[3];          /* +0x004 GUESS: name; floats (their bits): the point near the player it
                                         aims at, set every update (enemy_get_player_point) */
    float position[3];             /* +0x010 GUESS: name; floats (their bits): its model's (field_20)
                                         position, read every update (level_object_get_position) */
    int32 number;                  /* +0x01c 1, 2, ...: its place among the region's enemies */
    int32 field_20;                /* +0x020 GUESS: its model (an object) */
    int32 field_24;                /* +0x024 */
    int32 field_28;                /* +0x028 an object; level_object_set_visible(field_28, 0) when it
                                         dies */
    LevelObject *field_2c;         /* +0x02c type 2: the object 0x3B68CA5D (enemy_setup_type) */
    float startPosition[3];        /* +0x030 floats (their bits): its object's position at setup;
                                         enemy_spawn puts it back there when field_278 is set */
    float health;                  /* +0x03c a float (its bits); > 0 alive, shown in the health bar */
    CombatRegion *region;          /* +0x040 the region that created it */
    int32 animations[7];           /* +0x044 GUESS: names; its animations' indexes (animations_find,
                                         enemy_setup_type); [0] played looping while it hops (enemy_hop_away),
                                         [2] the lunge's (enemy_lunge) */
    int32 field_60;                /* +0x060 */
    int32 field_64;                /* +0x064 an animation: types 5 and 8 play it once to end an attack
                                         (enemy_end_attack) */
    int32 field_68;                /* +0x068 set once that animation has started */
    LevelObject *field_6c;         /* +0x06c the objects 0x11218F6E and 0x2E48DA58 (enemy_setup_type) */
    LevelObject *field_70;         /* +0x070 */
    KHApp *app;                    /* +0x074 GetAppInstance() at creation */
    float field_78;                /* +0x078 floats (their bits) by type (enemy_setup_type) */
    float field_7c;                /* +0x07c */
    int32 mode;                    /* +0x080 1: the code at 0x0011db34 runs instead of the states
                                         (field_90); 3 the enemy whose turn it is, 2 the others
                                         (combat_region_update_turns) */
    int32 field_84;                /* +0x084 a state machine: 3001 first (enemy_reset_states) */
    int32 field_88;                /* +0x088 a state machine: 2001 first; 2004: the alive behaviour runs even
                                         at 0 health, and the recoil after a full hit (enemy_take_hit); in
                                         2005 - 2008 an ordinary swing hurts it */
    int32 field_8c;                /* +0x08c a state machine: 6001 first */
    int32 field_90;                /* +0x090 the state while mode is 1: 7001, 7002, 7003 */
    int32 firstAttack;             /* +0x094 GUESS: names; its turn's attacks (enemy_turn): 2005 leap
                                         or 2006 swing, */
    int32 secondAttack;            /* +0x098 then 2007 lunge or 2008 plain attack */
    int32 field_9c;                /* +0x09c a state machine: 4001 first */
    int32 waitState;               /* +0x0a0 enemy_wait: 5001 idle, 5002 waiting */
    int32 state;                   /* +0x0a4 1001 waiting, 1002 alive, 1003 dying, 1004 gone */
    float walkStart[3];            /* +0x0a8 GUESS: names. Floats (their bits): where its walk starts, its
                                         position when enemy_roam plans one */
    float walk[2];                 /* +0x0b4 the walk (x, y): planned as the whole step, fitted by
                                         enemy_fit_walk, then made a speed (per ms) */
    int32 waitUntil;               /* +0x0bc enemy_wait: the time (ms) the wait ends */
    int32 lastStepTime;            /* +0x0c0 GUESS: name; the time (ms) of its last closing-in step
                                         (enemy_close_in) */
    int32 walkStartTime;           /* +0x0c4 the time (ms) its walk started */
    int32 walkDuration;            /* +0x0c8 the walk's length in ms (|walk| * walkPace) */
    int32 roamUntil;               /* +0x0cc GUESS: name; the time (ms) it roams until, between turns
                                         (state 2003, enemy_turn) */
    float walkDistance;            /* +0x0d0 a float (its bits): the squared distance to the player's
                                         point, kept by enemy_roam */
    uint8 unknown_0d4[0x18];       /* +0x0d4 */
    float field_ec;                /* +0x0ec floats (their bits) by type: 0.5 and 1.75 by default */
    float field_f0;                /* +0x0f0 (enemy_setup_type) */
    int32 turnCount;               /* +0x0f4 GUESS: name; its turns so far: they pick its attacks */
    int32 walkAway;                /* +0x0f8 1: the walk was picked away from the player (the next tries
                                         take the next directions); 0: at random */
    int32 walkDirection;           /* +0x0fc the index in ENEMY_WALK_DIRECTIONS */
    int32 animation;               /* +0x100 GUESS: name; the animation it plays (enemy_play_animation), -1
                                         none */
    int32 type;                    /* +0x104 1-11, from the region's enemy name (combat_region_setup) */
    int32 field_108;               /* +0x108 when set (or for type 2) its health bar is shown */
    int32 alwaysHurt;              /* +0x10c GUESS: name; set for types 2 - 9 (enemy_setup_type): every
                                         hit in range is a full hit (enemy_take_hit) */
    int32 ignoresState7;           /* +0x110 GUESS: name; set for type 9: hits in player state 7 are
                                         ignored */
    float walkRange;               /* +0x114 GUESS: name. A float (its bits): the squared distance below
                                         which enemy_roam walks away from the player */
    int32 walkPace;                /* +0x118 the ms a walk takes per unit */
    float field_11c;               /* +0x11c a float (its bits) by type: 0.004 by default
                                         (enemy_setup_type) */
    int32 field_120;               /* +0x120 cleared by enemy_reset_states */
    int32 hitCooldown;             /* +0x124 GUESS: name; ms a full hit keeps it from being hit again:
                                         2500, 1500 for types 2 and 5 (enemy_setup_type) */
    int32 hitCooldownLeft;         /* +0x128 the cool-down left (enemy_update subtracts the elapsed time);
                                         no hit lands while above 0 */
    int32 field_12c;               /* +0x12c another countdown */
    int32 field_130;               /* +0x130 */
    LevelObject *field_134;        /* +0x134 type 1: the object 0x3D8F67C0 (enemy_setup_type) */
    int32 actionSteps[8];          /* +0x138 the step of each of its action sequences: 0x65 first, 0x66 next
                                         (+0x138 used by enemy_end_attack, +0x13c by enemy_attack_step); GUESS:
                                         names */
    uint8 unknown_158[0x4];        /* +0x158 */
    int32 lungeUntil;              /* +0x15c GUESS: names (enemy_lunge); the time (ms) its step
                                         ends */
    int32 actionUntil[2];          /* +0x160 GUESS: names; the time (ms) the step of actionSteps[0] / [1]
                                         ends (enemy_end_attack) */
    int32 leapUntil;               /* +0x168 GUESS: name; the time (ms) the step of actionSteps[3] ends
                                         (enemy_leap_attack) */
    int32 attackUntil;             /* +0x16c GUESS: name; the time (ms) the step of actionSteps[2] ends
                                         (enemy_swing_attack, enemy_near_attack) */
    int32 effectUntil;             /* +0x170 GUESS: name; the time (ms) its hurt animation ends
                                         (enemy_hurt_step) */
    int32 dyingUntil;              /* +0x174 GUESS: name; the time (ms) the effect of a dying enemy ends
                                         (enemy_dying_step, types other than 1) */
    int32 actionAnimations[3];     /* +0x178 animations of its action sequences (enemy_setup_type): [0]
                                         loops after one, [2] the attack's (enemy_end_attack) */
    float leapStart[3];            /* +0x184 GUESS: name; floats (their bits): its model's position when
                                         the leap starts (enemy_leap_attack) */
    float lungeStart[3];           /* +0x190 floats (their bits): its model's position when the lunge
                                         starts */
    int32 (*field_19c)(Enemy *enemy, int32 now); /* +0x19c alive, mode 2 and field_130 == 0:
                                         between its turns (GUESS: the waiting behaviour) */
    int32 (*field_1a0)(Enemy *enemy, int32 now); /* +0x1a0 alive, otherwise: during its turn
                                         (mode 3; GUESS: the attacking behaviour) */
    uint32 hopScripts[10];         /* +0x1a4 GUESS: names (enemy_hop_away). The spots' level object names
                                         (hashes, game_find_object): the object whose script runs on landing */
    float hopSpots[10][3];         /* +0x1cc floats (their bits): the spots it hops between, those objects'
                                         positions (enemy_setup_type) */
    float hopSpeed[3];             /* +0x244 floats (their bits): the spot it hops to, then the way
                                         there per ms */
    int32 hopSpot;                 /* +0x250 the spot it hops to */
    float hopStart[3];             /* +0x254 floats (their bits): where the hop starts */
    int32 hopDuration;             /* +0x260 ms */
    int32 hopStartTime;            /* +0x264 the time (ms) the hop started */
    int32 hopLastStep;             /* +0x268 the time (ms) of its last step */
    uint8 unknown_26c[0x4];        /* +0x26c */
    int32 field_270;               /* +0x270 1 at creation */
    int32 field_274;               /* +0x274 ms by type: 1000 by default (enemy_setup_type) */
    int32 field_278;               /* +0x278 when set, enemy_spawn moves its object back to
                                         startPosition */
    float field_27c;               /* +0x27c a float (its bits) by type, 0 by default */
};

struct LevelObject {
    LevelObject(ISwerveObject *node, char *name);   /* level_object_create, 0x0010B8CC */

    ~LevelObject();   /* level_object_destroy, 0x0010CAB0 */

    int32 runScript(int32 which);   /* level_object_run_script, 0x00110860 */
    int32 getSurface(float x, float y, float *bottom, float *top, float radius);   /* level_object_get_surface, 0x001136C8 */
    float getHeight();   /* level_object_get_height, 0x00113784 */
    void getPosition(float *position);   /* level_object_get_position, 0x00113CC4 */
    int32 isVisible();   /* level_object_is_visible, 0x00114750 */
    void setup(int32 *error);   /* level_object_setup, 0x00118910 */
    int32 allows(float x, float y, float z, float radius, float height);   /* level_object_allows, 0x00119C10 */
    CollisionShape *findBlockingShape(float x, float y, float z, float radius, float height);   /* level_object_find_blocking_shape, 0x00119CE0 */
    void loadClipart(int32 addAnimations, int32 createObjects, int32 duplicate, int32 optional, int32 *error);   /* level_object_load_clipart, 0x0011B044 */
    void setPicking(int32 enable);   /* level_object_set_picking, 0x0011FC80 */
    int32 setPosition(float x, float y, float z);   /* level_object_set_position, 0x0011FD90 */
    void setVisible(int32 visible);   /* level_object_set_visible, 0x001201CC */
    LevelObject *updateTrigger(float x, float y, float z, float radius, float height, float heading);   /* level_object_update_trigger, 0x001213FC */
    void unloadClipart(int32 dropAnimations, int32 destroyChildren);   /* level_object_unload_clipart, 0x0012164C */
    void update(int32 now, int32 elapsed);   /* level_object_update, 0x0012407C */

    uint8 kind;                    /* +0x000 0 LevelObject, 1 MotionEntity, 2 Character (character_create,
                                         0x338 bytes), 3 "Camera" (camera_create, 0x214 bytes), 4 CombatRegion,
                                         5 BossCombatRegion; 2 and 3 are MotionEntity subclasses */
    uint8 unknown_001[0x3];        /* +0x001 */
    LevelObject *parent;           /* +0x004 the object of the nearest named node above it, or 0 for the
                                         "NoParent" tag */
    ISwerveObject *node;           /* +0x008 its scene node (AddRef'd) */
    uint32 nameId;                 /* +0x00c the hash (string_hash) of its name */
    ISwerveObject *field_10;       /* +0x010 a second node, 0 at creation; its picking follows node's
                                         (level_object_set_picking) */
    char *clipart;                 /* +0x014 GUESS: name; 0 at creation; the name of its clipart (script
                                         loadClipart, or the first word of its node's user data,
                                         level_object_setup), loaded by level_object_load_clipart */
    ISwerveObject *clipartNode;    /* +0x018 GUESS: name; its clipart's scene (level_object_load_clipart),
                                         unloaded by level_object_unload_clipart; 0 at creation */
    int32 clipartLoaded;           /* +0x01c GUESS: name; 0 at creation, 1 once level_object_load_clipart
                                         has loaded its clipartNode; unloadClipart needs it */
    int32 field_20;                /* +0x020 level_object_destroy passes it and field_24 to
                                         level_object_unload_clipart (dropAnimations, destroyChildren) */
    int32 field_24;                /* +0x024 */
    int32 field_28;                /* +0x028 level_object_load_clipart's `duplicate`
                                         (level_object_setup) */
    int32 field_2c;                /* +0x02c level_object_load_clipart's `optional`
                                         (level_object_setup) */
    int32 field_30;                /* +0x030 0 at creation */
    int32 scriptsEnabled;          /* +0x034 GUESS: name; 1 at creation; its trigger runs its onEntry /
                                         onExit scripts only while set (setScriptOn / setScriptOff,
                                         character_lift) */
    int32 field_38;                /* +0x038 1 at creation */
    int32 field_3c;                /* +0x03c 1 at creation */
    int32 field_40;                /* +0x040 0 at creation; while set, level_object_update reads the
                                         position from the scene every update (a moving object) */
    int32 field_44;                /* +0x044 0 at creation; while set, level_object_update aligns its node
                                         to the active camera */
    int32 field_48;                /* +0x048 0 at creation */
    int32 field_4c;                /* +0x04c 0 at creation */
    int32 field_50;                /* +0x050 0 at creation */
    int32 hasTriggerScripts;       /* +0x054 GUESS: name; 0 at creation; set when it has an onEntry or
                                         onExit script (level_object_setup): game_update_objects runs its
                                         trigger */
    int32 playerInside;            /* +0x058 GUESS: name; 0 at creation; the player has entered it
                                         (level_object_update_trigger) */
    int32 visible;                 /* +0x05c GUESS: name; its node's rendering flag, as last asked
                                         (level_object_is_visible) */
    int32 needsFacing;             /* +0x060 GUESS: name; 0 at creation; set with facingAngle by its
                                         node's user parameter 0x32CA0CC6 (level_object_setup) */
    float facingAngle;             /* +0x064 a float (its bits), degrees: the player enters only facing it
                                         within +-facingAngle, and leaves when turning beyond it */
    float position[3];             /* +0x068 floats (their bits): x, y, z (level_object_get_position); z is
                                         the bottom (callers add half the height for the middle) */
    float previousPosition[3];     /* +0x074 GUESS: name; floats (their bits): position before the last
                                         update (level_object_update) */
    float radius;                  /* +0x080 a float (its bits): the first scene shape's radius, or 0
                                         (level_object_setup) */
    KHApp *app;                    /* +0x084 GetAppInstance() at creation */
    int32 updateTime;              /* +0x088 GUESS: names; the last update's now and elapsed (ms) */
    int32 updateElapsed;           /* +0x08c */
    CollisionShape *sceneShapes[20]; /* +0x090 the shapes of the nodes of its scene with user parameter
                                         0x019E5BAF (game_add_collision_shapes, through
                                         game_collect_collision_shapes) */
    int32 sceneShapeCount;         /* +0x0e0 0 at creation */
    CollisionShape *shapes[2];     /* +0x0e4 the shapes its node's user parameter 0x2101870D lists */
    int32 shapeCount;              /* +0x0ec 0 at creation */
    ScriptCommand * *scripts[4];   /* +0x0f0 its event scripts (level_object_run_script), parsed by
                                         level_object_setup from its node's user parameters: onInit, onEntry,
                                         onExit and onUIAction (their string_hash 0x3310A2A1, 0x0B090BAC,
                                         0x08E8548D, 0x19631267); 0 at creation */
    int32 scriptLengths[4];        /* +0x100 their numbers of commands */
};

struct MotionEntity : public LevelObject {
    MotionEntity(ISwerveObject *node, char *name);   /* motion_entity_create, 0x0010B5E8 */

    ~MotionEntity();   /* motion_entity_destroy, 0x0010C8B8 */

    void rotateByHeading(float *vector);   /* motion_entity_rotate_by_heading, 0x0010ECB8 */
    void beginMoveTo(float x, float y, float z, int32 onGround, int32 curveX, int32 curveY, int32 curveZ, int32 delay, int32 duration, float speed, int32 endField38, int32 endScriptsEnabled, int32 endVisible, float bounceHeight, float bounceDamping, LevelObject *scriptObject);   /* motion_entity_move_to, 0x0011316C */
    float getPitch();   /* motion_entity_get_pitch, 0x00114898 */
    float getHeading();   /* motion_entity_get_heading, 0x001148A0 */
    void setup(int32 *error);   /* motion_entity_setup, 0x001180C4 */
    int32 moveBy(float dx, float dy, float dz, int32 relative);   /* motion_entity_move_by, 0x0011CA70 */
    int32 translateBy(float dx, float dy, float dz, int32 relative);   /* motion_entity_translate_by, 0x0011CA8C */
    void reset();   /* motion_entity_reset, 0x0011E07C */
    void pitchBy(float angle);   /* motion_entity_pitch_by, 0x0011E36C */
    void turn(float angle);   /* motion_entity_turn, 0x0011E3C0 */
    void startTurn(float angle, float speed);   /* motion_entity_start_turn, 0x0011E530 */
    void setPitch(float pitch);   /* motion_entity_set_pitch, 0x00120244 */
    void setHeading(float heading);   /* motion_entity_set_heading, 0x00120290 */
    void update(int32 now, int32 elapsed);   /* motion_entity_update, 0x0012312C */

    float *speeds;                 /* +0x110 GUESS: name; floats (their bits) per ms, one per movement mode
                                         (the node's user parameter 0x3488ACED / 1000, motion_entity_setup);
                                         0 at creation */
    float *speedsCopy;             /* +0x114 GUESS: name; the same values, kept apart; only freed */
    float field_118;               /* +0x118 a float (its bits): the node's user parameter 0x1DED5D32 / 1000
                                         (motion_entity_setup) */
    float field_11c;               /* +0x11c the same value */
    float field_120;               /* +0x120 a float (its bits); 0 at creation (character_create); the pitch
                                         motion_entity_setup applies (motion_entity_pitch_by) */
    float field_124;               /* +0x124 a float (its bits); 0 at creation; the heading it applies
                                         (motion_entity_turn) */
    LevelObject *orbitCenter;      /* +0x128 0 at creation; when set, motion_entity_turn moves the entity
                                         around it (the camera around its target) */
    int32 field_12c;               /* +0x12c 0 at creation; an object (LevelObject *) it rides on: each
                                         update it moves by the last step of that object
                                         (motion_entity_update) */
    float pitch;                   /* +0x130 a float (its bits): the up/down angle, in degrees, -180..180
                                         (motion_entity_get_pitch / _set_pitch / _pitch_by) */
    float pitchAxis[3];            /* +0x134 floats (their bits): the pitch's axis, (1, 0, 0)
                                         (motion_entity_setup); pitch and pitchAxis are pitchNode's
                                         orientation (JSR-184 1.1, Transformable.setOrientation) */
    float heading;                 /* +0x140 a float (its bits): the direction it faces, in degrees,
                                         -180..180 (motion_entity_get_heading / _turn / _start_turn) */
    float headingAxis[3];          /* +0x144 floats (their bits): the heading's axis, (0, 0, 1)
                                         (motion_entity_setup); the node's orientation */
    int32 moving;                  /* +0x150 GUESS: names (motion_entity_move_to, motion_entity_update); 1
                                         while a scripted move runs */
    int32 turning;                 /* +0x154 0 at creation; 1 while a turn started by motion_entity_start_turn
                                         runs */
    ISwerveObject *pitchNode;      /* +0x158 GUESS: name; 0 at creation; its node's first child as a
                                         Group (QueryInterface 9, SWV_GROUP; motion_entity_setup),
                                         handed &pitch (SetOrientation, slot +0x5c) whenever the pitch
                                         changes; released by motion_entity_destroy */
    float restTranslation[3];      /* +0x15c floats (their bits): its node's translation at set-up
                                         (motion_entity_setup; Transformable.getTranslation) */
    float moveFrom[3];             /* +0x168 floats (their bits): where the move started */
    float moveTo[3];               /* +0x174 floats (their bits): its target */
    float moveDelta[3];            /* +0x180 floats (their bits): moveTo - moveFrom */
    int32 moveCurves[3];           /* +0x18c per axis: 0 linear, 1 1 - cos, 2 sin */
    uint8 endField38;              /* +0x198 at the end: LevelObject.field_38 (0 or 1; else unchanged) */
    uint8 endScriptsEnabled;       /* +0x199 at the end: LevelObject.scriptsEnabled (the same) */
    uint8 endVisible;              /* +0x19a 0: hidden at the end */
    uint8 unknown_19b[0x1];        /* +0x19b */
    LevelObject *moveScriptObject; /* +0x19c run its script 0x03AD1271 at the end, when set */
    int32 moveTime;                /* +0x1a0 ms into the move; negative during the delay */
    int32 moveDuration;            /* +0x1a4 ms; negative: from the distance and moveSpeed */
    float moveSpeed;               /* +0x1a8 a float (its bits): units per ms */
    int32 moveStarted;             /* +0x1ac set once the delay has passed */
    float bounceHeight;            /* +0x1b0 floats (their bits): a bounce after the move (0 none), */
    float bounceDamping;           /* +0x1b4 its height's factor per bounce, */
    float bounceOffset;            /* +0x1b8 the height left in the current bounce */
    float bounceBase;              /* +0x1bc and the z it bounces from */
    float turnAngle;               /* +0x1c0 a float (its bits): the angle left to turn, positive */
    float turnSpeed;               /* +0x1c4 a float (its bits): the turn speed, its sign the direction */
};

struct Camera : public MotionEntity {
    Camera(ISwerveObject *node, char *name);   /* camera_create, 0x0010B3E8 */

    ~Camera();   /* camera_destroy, 0x0010C73C */

    void avoidWalls(float *from, float *to);   /* camera_avoid_walls, 0x0010E280 */
    void findTarget();   /* camera_find_target, 0x001135DC */
    void setup(int32 *error);   /* camera_setup, 0x00117D30 */
    void onKey(int32 key);   /* camera_on_key, 0x0011A4A0 */
    void setFocus(LevelObject *target, int32 field_1d0, float targetHeading, int32 snap);   /* camera_set_focus, 0x0011F394 */
    void moveFocus(float x, float y, float z, int32 elapsed);   /* camera_move_focus, 0x0011F680 */
    void setYaw(float angle);   /* camera_set_yaw, 0x001202CC */
    void pitchOverGround(float *point, int32 elapsed);   /* camera_pitch_over_ground, 0x00121780 */
    void recenterYaw(int32 elapsed);   /* camera_recenter_yaw, 0x00121B98 */
    void update(int32 now, int32 elapsed);   /* camera_update, 0x00122B90 */

    ISwerveObject *field_1c8;      /* +0x1c8 the Swerve Camera (the pitch node's grandchild) that
                                         game_activate_camera makes the World's active camera; 0 at creation,
                                         released by camera_destroy */
    LevelObject *target;           /* +0x1cc the object it follows (the player's character, name hash
                                         0x10C617E4) */
    int32 field_1d0;               /* +0x1d0 setCameraFocus's flag[2] (camera_set_focus) */
    float targetHeading;           /* +0x1d4 a float (its bits), degrees: the target's heading, saved by
                                         camera_update; camera_recenter_yaw turns the yaw behind it */
    float view[3];                 /* +0x1d8 floats (their bits): setCameraFocus's named views (STANDARD_VIEW
                                         90, 0, 10; HIGH_VIEW 60, 45, 45; ...) */
    uint32 fixedView;              /* +0x1e4 GUESS: name; when set, camera_update skips the ground pitch
                                         (camera_pitch_over_ground) and the wall check (camera_avoid_walls);
                                         0 at creation, set nowhere else in the listing */
    int32 activeRotation;          /* +0x1e8 setActiveRotOn / setActiveRotOff */
    float focus[3];                /* +0x1ec floats (their bits): a point it looks at (matchPosition) */
    float pitch;                   /* +0x1f8 a float (its bits), degrees (GUESS: name): how far above the
                                         focus it sits, z = focus + sin pitch * distance; setXRot's angle;
                                         10.0 from matchPosition; 0 at creation */
    float yaw;                     /* +0x1fc a float (its bits), degrees (GUESS: name): its direction around
                                         the focus, x, y = focus - (cos yaw, sin yaw) * cos pitch * distance
                                         (the update camera_update); setYRot - 90 (camera_set_yaw); 0 at
                                         creation */
    int32 recenterHeld;            /* +0x200 GUESS: name; set while Forwards or Backwards
                                         (Progress.controls[0] / [1]) or AVK_UP / AVK_DOWN is held
                                         (camera_on_key), cleared by
                                         kh_OnKeyRelease; while set and the target moves, camera_update turns
                                         the yaw behind it */
    ISwerveObject *field_204;      /* +0x204 a RayIntersection (class 0x15) made by camera_setup, for
                                         camera_avoid_walls's picks; 0 at creation, released by
                                         camera_destroy */
    float distance;                /* +0x208 a float (its bits; GUESS: name): how far it is from the focus;
                                         3.5 at creation, eased back to 3.5 by the update */
    float groundOffset;            /* +0x20c a float (its bits; GUESS: name): how far above the target's
                                         middle the camera must be to stay 1.5 above the ground under it
                                         (camera_pitch_over_ground); 0 at creation */
    int32 skipCollision;           /* +0x210 GUESS: name; when set, the next update skips the wall check
                                         (camera_avoid_walls) and clears it; set by camera_set_yaw; 0 at
                                         creation */
};

struct Character : public MotionEntity {
    Character(ISwerveObject *node, char *name);   /* character_create, 0x0010B70C */

    ~Character();   /* character_destroy, 0x0010C92C */

    void attack(int32 attack);   /* character_attack, 0x0010DB04 */
    int32 blockMove(float *move);   /* character_block_move, 0x0010E448 */
    void die();   /* character_die, 0x0010F1FC */
    int32 fitMove(float *move, float *ground);   /* character_fit_move, 0x00110190 */
    void dropItem(int32 notBehind, LevelObject *target);   /* character_drop, 0x00110564 */
    void moveByKeys(float *move);   /* character_move_by_keys, 0x0011386C */
    void stopAnimations();   /* character_stop_animations, 0x0011492C */
    void takeHit(float damage);   /* character_take_hit, 0x0011498C */
    void setup(int32 *error);   /* character_setup, 0x00118318 */
    void onKey(int32 key);   /* character_on_key, 0x0011A4D8 */
    void onKeyRelease(int32 key);   /* character_on_key_release, 0x0011AAD0 */
    void freezeHeldKeys();   /* character_freeze_held_keys, 0x0011AB60 */
    int32 lift(LevelObject *object);   /* character_lift, 0x0011ADD0 */
    void updateAnimations(float *move);   /* character_update_animations, 0x0011BB9C */
    int32 playAnimation(int32 index, int32 channel, int32 loop);   /* character_play_animation, 0x0011CC64 */
    void getRootOffset(float *offset);   /* character_get_root_offset, 0x0011DE04 */
    void reset();   /* character_reset, 0x0011E0B4 */
    void setControlDirection(int32 direction);   /* character_set_control_direction, 0x0011F66C */
    void setState(int32 state);   /* character_set_state, 0x0011F8E0 */
    void update(int32 now, int32 elapsed);   /* character_update, 0x00123588 */

    int32 state;                   /* +0x1c8 0xc at creation; the action key starts an attack in states 4, 5,
                                         6, 0x11 and 0x12, forwards turns 0x11 into 0x13 */
    int32 field_1cc;               /* +0x1cc 10 at creation; 0xb and 8 set by the action key */
    int32 field_1d0;               /* +0x1d0 character_set_state does not enter 0xe while it is 0xe */
    int32 field_1d4;               /* +0x1d4 field_1cc as the last update left it (character_update) */
    int32 controllable;            /* +0x1d8 1 at creation (character_create); the keys move it only while set */
    ISwerveObject *field_1dc;      /* +0x1dc the game scene's object with user id 0x0F846A96 (Find); its
                                         slot +0x48 fills field_1f8 */
    ISwerveObject *field_1e0;      /* +0x1e0 the object with user id 0x0D44B786 */
    ISwerveObject *field_1e4;      /* +0x1e4 the object with user id 0x1DFBEC7F; its slot +0x8c is called
                                         with 0 */
    ISwerveObject *field_1e8;      /* +0x1e8 the object with user id 0x314D49C5 */
    ISwerveObject *field_1ec;      /* +0x1ec the object with user id 0x0A893452 */
    ISwerveObject *shadow;         /* +0x1f0 the scene "CharacterShadow" (app_context_add_object) */
    int32 hasShadow;               /* +0x1f4 1 when shadow was loaded */
    float restTranslation[3];      /* +0x1f8 floats (their bits): field_1dc's translation at setup (slot
                                         +0x48; character_get_root_offset) */
    float climbTop;                /* +0x204 GUESS: names (character_set_state, states 4 - 6); floats (their
                                         bits): the climbed object top z, */
    float climbBase;               /* +0x208 its bottom z + half the height of the character */
    int32 targets[3];              /* +0x20c entities the player's attacks hit: [0] the current target
                                         (boss_combat_region_hit_target), [n] the one of the enemy numbered n;
                                         set by the enemies (enemy_set_target) and boss_combat_region_update */
    float targetPosition[3];       /* +0x218 floats (their bits): targets[0]'s position when an
                                         attack starts (character_attack) */
    int32 field_224;               /* +0x224 set to 1 when the Magic key refills MP with an item */
    int32 field_228;               /* +0x228 7 at creation; the player's state handed to the hit
                                         functions: the attack under way (character_attack: 7 the
                                         keyblade, 0-2 a spell) */
    int32 selectedSpell;           /* +0x22c 0-2, or 8 for a random known one (character_on_key) */
    LevelObject *spellEffect;      /* +0x230 GUESS: name; the effect object of the spell cast last
                                         (character_attack) */
    LevelObject *targetEffects[2]; /* +0x234 GUESS: name; the level objects named by hash 0x2BB0C920 and
                                         0x19DB98DB (game_find_object): spell 2 puts one on each target it hits
                                         (character_update) */
    CombatRegion *combatRegion;    /* +0x23c the combat region it is in, or 0 */
    BossCombatRegion *bossCombatRegion; /* +0x240 the boss combat region it is in, or 0 */
    int32 field_244;               /* +0x244 cleared when the action key starts an attack; the tree or ladder
                                         climbed (script setCharacterMode) */
    LevelObject *hangTarget;       /* +0x248 script setCharacterMode HANG's second object */
    LevelObject *carried;          /* +0x24c GUESS: name; the object it carries (character_lift; character_drop
                                         clears it) */
    LevelObject *mirrorObject;     /* +0x250 script setMirror: the object, or 0 */
    float mirrorOffset[3];         /* +0x254 floats (their bits) */
    float mirrorAngle;             /* +0x260 a float (its bits) */
    int32 mirrorFlags[4];          /* +0x264 -X, -Y, -Z, -R */
    int32 swimNoClimb;             /* +0x274 script setCharacterMode SWIM: 1 for SWIM_NO_CLIMB */
    uint8 forwardsHeld;            /* +0x278 the movement keys: 0 up, 1 held (character_on_key, from its */
    uint8 backwardsHeld;           /* +0x279 Controls binding or its arrow key: AVK_UP, AVK_DOWN, AVK_LEFT, */
    uint8 leftHeld;                /* +0x27a AVK_RIGHT, and AVK_SELECT for the action), 2 held since before */
    uint8 rightHeld;               /* +0x27b an interruption (character_freeze_held_keys: ignored until */
    uint8 actionHeld;              /* +0x27c released, character_on_key_release); character_move_by_keys
                                         reads them */
    uint8 unknown_27d[0x3];        /* +0x27d */
    int32 controlDirection;        /* +0x280 -1: the movement keys are reversed (forwards <-> backwards,
                                         left <-> right; character_move_by_keys), else normal; set by the level
                                         script (character_set_control_direction) */
    int32 field_284;               /* +0x284 set to 1 by a script setCombatRegion without a region */
    float field_288;               /* +0x288 a float (its bits); level data 0x1218EC09 */
    float field_28c;               /* +0x28c a float (its bits); level data 0x2073D363 */
    float field_290;               /* +0x290 a float (its bits): the fall left (character_move_by_keys); 0 at creation */
    float field_294;               /* +0x294 a float (its bits): float_divide(level data 0x1932DEDD,
                                         1000.0) */
    int32 field_298;               /* +0x298 when set (or field_29c), a move leaves its state alone
                                         (character_block_move) */
    int32 field_29c;               /* +0x29c landing makes field_1cc 10 when set, 9 when not; when set,
                                         falling off steps it 0.5 aside first (character_fit_move) */
    int32 attackTime;              /* +0x2a0 GUESS: name; 0 at creation; the attack's length in ms
                                         (character_attack) */
    int32 layered;                 /* +0x2a4 0 at creation; 1 while channels 2 and 3 are in use */
    int32 field_2a8;               /* +0x2a8 5000 when it enters state 0xc (character_set_state) */
    int32 animation;               /* +0x2ac the animation on channel 0, -1 none */
    int32 channelTwoAnimation;     /* +0x2b0 the animation on channel 2, -1 none */
    int32 channelThreeAnimation;   /* +0x2b4 the animation on channel 3, -1 none */
    int32 animations[29];          /* +0x2b8 its animations' indexes, found by user id (character_setup); 9-12
                                         play at speed 2.0, 19, 21 and 27 at 1.5 */
    float lastPosition[3];         /* +0x32c GUESS: name; floats (their bits): its position as the last
                                         update left it (character_update) */
};

struct CombatRegion : public LevelObject {
    CombatRegion(ISwerveObject *node, char *name);   /* combat_region_create, 0x0010B478 */

    ~CombatRegion();   /* combat_region_destroy, 0x0010C790 */

    int32 allEnemiesDefeated();   /* combat_region_all_enemies_defeated, 0x0010D2FC */
    int32 allEnemiesWaiting();   /* combat_region_all_enemies_waiting, 0x0010D354 */
    int32 takeOne();   /* combat_region_take_one, 0x0010F2CC */
    int32 takeAttackToken();   /* combat_region_take_attack_token, 0x00114910 */
    int32 hitEnemies(int32 targetNumber, float damage, float x, float y, float z, int32 playerState);   /* combat_region_hit_enemies, 0x00114A94 */
    void setup(int32 context);   /* combat_region_setup, 0x00117DD8 */
    void updateTurns(int32 now);   /* combat_region_update_turns, 0x0011A2F4 */
    void releaseAttackToken();   /* combat_region_release_attack_token, 0x0011DE64 */
    void enemiesEnterMode2();   /* combat_region_enemies_enter_mode_2, 0x0011F280 */
    void enemiesEnterMode1();   /* combat_region_enemies_enter_mode_1, 0x0011F630 */
    void update(int32 now, int32 elapsed);   /* combat_region_update, 0x00122F98 */

    int32 active;                  /* +0x110 0 at creation; GUESS: the player is in its area */
    ItemDrops *itemDrops;          /* +0x114 its item drops (item_drops_create; updated by
                                         item_drops_update) */
    float enemyMaximumHealth;      /* +0x118 a float (its bits); level data, default 5.0 */
    float field_11c;               /* +0x11c a float (its bits); level data, default 1.0: the damage its
                                         enemies' hits deal (enemy_hit_player_if_near) */
    int32 field_120;               /* +0x120 level data; below 5 the item drops get 1.0, else 2.0 */
    int32 waves;                   /* +0x124 level data */
    int32 enemiesPerWave;          /* +0x128 level data */
    int32 enemyCount;              /* +0x12c enemy objects: 2 for type 1, else 1; at most enemiesPerWave */
    int32 state;                   /* +0x130 1 at creation; 1 waiting, 2 fighting, 3 the player left during a wave (GUESS) */
    int32 wavesLeft;               /* +0x134 */
    int32 enemiesLeftInWave;       /* +0x138 combat_region_take_one takes them one by one */
    int32 turnPhase;               /* +0x13c GUESS: name; 1 between its enemies' turns (at creation, and
                                         when state 2 ends), 2 during one (combat_region_update_turns) */
    int32 turnTime;                /* +0x140 GUESS: name; when the phase ends (ms): a turn lasts 5 s + 1 s
                                         per health point; 0 at creation */
    uint8 unknown_144[0x4];        /* +0x144 */
    int32 field_148;               /* +0x148 1 at creation; when set, each enemy's vtable slots 0 and +0xc
                                         run once */
    Enemy * *enemies;              /* +0x14c enemyCount of them */
    int32 turnEnemy;               /* +0x150 GUESS: name; the index of the enemy whose turn it is; 0 at
                                         creation */
    int32 attackToken;             /* +0x154 0 at creation; 1 while one of its enemies holds it
                                         (combat_region_take_attack_token / _release_attack_token) */
};

struct BossCombatRegion : public LevelObject {
    BossCombatRegion(ISwerveObject *node, char *name);   /* boss_combat_region_create, 0x0010B870 */

    ~BossCombatRegion();   /* boss_combat_region_destroy, 0x0010CA1C */

    Hitsphere *findHitsphere(int32 entity);   /* boss_combat_region_find_hitsphere, 0x00112C9C */
    void throwHitsphere(Hitsphere *hitsphere, float x, float y, float z);   /* boss_combat_region_throw, 0x00113030 */
    int32 pickMarker();   /* boss_combat_region_pick_marker, 0x00114638 */
    int32 hitTarget(int32 targetNumber, float damage, float x, float y, float z, int32 playerState);   /* boss_combat_region_hit_target, 0x00114B48 */
    void setup(int32 *error);   /* boss_combat_region_setup, 0x0011868C */
    void placeHitsphere(Hitsphere *hitsphere, int32 marker);   /* boss_combat_region_place_hitsphere, 0x0011C708 */
    void update(int32 now, int32 elapsed);   /* boss_combat_region_update, 0x00123D7C */

    int32 active;                  /* +0x110 0 at creation; GUESS: the player is in its area
                                         (boss_combat_region_update) */
    ItemDrops *itemDrops;          /* +0x114 its item drops (updated by item_drops_update) */
    LevelObject * *markers;        /* +0x118 GUESS: name; the level objects named in its level data (one per
                                         line; markerCount of them): the boss aims at a visible one
                                         (boss_combat_region_pick_marker) */
    int32 extraEntity;             /* +0x11c one more scene entity (id 0x2E583064): it can be targeted within
                                         3.0, and a hit hides it and clears its +0x34 (targetable) */
    Hitsphere * *hitspheres;       /* +0x120 */
    float field_124;               /* +0x124 a float (its bits), 1.0 at creation */
    int32 hitsphereCount;          /* +0x128 */
    int32 markerCount;             /* +0x12c how many markers it has */
    int32 field_130;               /* +0x130 1 at creation; when set, boss_combat_region_update runs each
                                         hitsphere's vtable slot 0 and fills the HUD from the first one, then
                                         clears it */
    uint8 unknown_134[0x4];        /* +0x134 */
    int32 *visibleMarkers;         /* +0x138 GUESS: name; markerCount words: the indexes of the visible
                                         markers (boss_combat_region_pick_marker) */
};

struct Game {
    Game(const char *levelName, int32 *error);   /* game_create, 0x0010A5D8 */

    ~Game();   /* game_destroy, 0x0010C2C4 */

    void startSequence(ISwerveObject *node, int32 id);   /* game_start_sequence, 0x0010ED54 */
    int32 fade(float from, float to, uint32 color, int32 time);   /* game_fade, 0x0011295C */
    int32 collectCollisionShapes(ISwerveObject *node, CollisionShape **shapes);   /* game_collect_collision_shapes, 0x00112CDC */
    int32 findFreeObjectSlot();   /* game_find_free_object_slot, 0x00112CFC */
    LevelObject *findObject(uint32 nameId);   /* game_find_object, 0x00112DBC */
    void extendBounds(ISwerveObject *node, float *minimum, float *maximum, int32 useVertices);   /* game_extend_bounds, 0x00113474 */
    float getSurfaceHeight(float x, float y, float z, float direction, int32 *found, int32 useTerrainLevel, float radius, int32 withObjects);   /* game_get_surface_height, 0x00114240 */
    void setup(int32 *error);   /* game_setup, 0x001150D0 */
    void setupObjects(int32 *error);   /* game_setup_objects, 0x00119A28 */
    CollisionShape *findBlockingShape(float x, float y, float z);   /* game_find_blocking_shape, 0x00119C60 */
    void onKey(int32 key, uint32 dwParam);   /* game_on_key, 0x0011A3EC */
    void clear();   /* game_clear, 0x0011DF14 */
    void activateCamera();   /* game_activate_camera, 0x0011F8AC */
    void setStaticCamera(int32 userId);   /* game_set_static_camera, 0x0011FFC0 */
    void destroyChildren(LevelObject *parent);   /* game_destroy_children, 0x0012070C */
    void extendBoundsByChildren(ISwerveObject *group, float *minimum, float *maximum, int32 useVertices);   /* game_extend_bounds_by_children, 0x00120BE8 */
    void addCollisionShapes(ISwerveObject *node, CollisionShape **shapes, int32 *count, int32 depth);   /* game_add_collision_shapes, 0x00120F8C */
    void createObjects(ISwerveObject *node, LevelObject *parent);   /* game_create_objects, 0x00121134 */
    void updateCarriedPlayer(int32 now, int32 elapsed);   /* game_update_carried_player, 0x0012171C */
    void updateObjects(int32 now, int32 elapsed);   /* game_update_objects, 0x00122450 */

    ISwerveObject *root;           /* +0x000 a scene whose level objects game_create creates */
    ISwerveObject *field_04;       /* +0x004 a scene loaded by app_context_add_object; its level objects are created
                                         too */
    ISwerveObject *characterGroup; /* +0x008 the "character_grp" scene, added to root (game_create) */
    ISwerveObject *generalScripts; /* +0x00c the "general_scripts" scene, added to root (game_create) */
    LevelObject *objects[120];     /* +0x010 0 = free slot (game_find_free_object_slot) */
    Camera *camera;                /* +0x1f0 the camera */
    ISwerveObject *field_1f4;      /* +0x1f4 the camera's Swerve Camera (Camera.field_1c8), kept by
                                         game_setup */
    Character *character;          /* +0x1f8 the player's character (game_create creates it from the scene's
                                         entity 0x0AD65F3D); its +0x20c is the current target */
    LevelObject *actionObject;     /* +0x1fc the object of the action shown (script addUIAction; cleared by
                                         removeUIAction) */
    uint8 unknown_200[0x4];        /* +0x200 */
    int32 terrainLevelSet;         /* +0x204 script setTerrainLevel: 1 with a level, 0 without */
    float terrainLevel;            /* +0x208 a float (its bits): that level's height */
    int32 field_20c;               /* +0x20c set to 1 by a script addUIText with flag 1 */
    float fadeAlpha;               /* +0x210 GUESS: names (the fade: game_fade); a float (its bits): the
                                         fade plane's alpha factor now */
    KHApp *app;                    /* +0x214 */
    ScriptSequence *sequences[5];  /* +0x218 GUESS: name; the running timed scripts
                                         (game_start_sequence); cleared at creation */
    ISwerveObject *fadePlane;      /* +0x22c the root's node with user id 0x334C8936, drawn only while a
                                         fade runs (picking and rendering disabled at creation) */
    int32 fadeTime;                /* +0x230 ms the fade has left */
    float fadeTarget;              /* +0x234 a float (its bits): the alpha factor the fade ends at */
    float fadeStep;                /* +0x238 a float (its bits): the alpha factor's change per ms */
};

struct ScreenStack {
    ScreenStack(KHApp *app);   /* screen_stack_create, 0x0010AC6C */

    ~ScreenStack();   /* screen_stack_destroy, 0x0010C3F8 */

    int32 handleEvent(int32 event);   /* screen_stack_handle_event, 0x00101AD8 */
    int32 menuAddButtons(Screen *screen, int32 count, const int32 *textIds, const int32 *selectEvents, const int32 *ids, int32 type, int32 x, int32 y, int32 width, int32 height, int32 gap, int32 vertical);   /* menu_add_buttons, 0x001053A8 */
    void screenAddHeading(UIElement *screen, uint32 color, int32 titleId, int32 bodyId);   /* screen_add_heading, 0x001055C4 */
    AECHAR *integerToWide(int32 value);   /* integer_to_wide, 0x00107ECC */
    int32 scale(int32 amount, int32 axis);   /* screen_stack_scale, 0x00107FD0 */
    AECHAR *getText(int32 textId);   /* screen_stack_get_text, 0x00107FEC */
    int32 topScreen();   /* screen_stack_top, 0x001080AC */
    int32 handleKey(int32 eventCode, int32 keyCode, int32 keyParameter);   /* screen_stack_handle_key, 0x001083D8 */
    void closeAll();   /* screen_stack_close_all, 0x00108FA0 */
    void closeTop(int32 redraw);   /* screen_stack_close_top, 0x00108FCC */
    void open(int32 *screen);   /* screen_stack_open, 0x001090B8 */
    uint32 graphicsSetColor(IGraphics *graphics, uint32 color, int32 which);   /* graphics_set_color, 0x0010A3E8 */
    uint32 displaySetColor(IDisplay *display, int32 which, uint32 color);   /* display_set_color, 0x0010A46C */
    void keyPickerUnbindDuplicates(int32 row);   /* key_picker_unbind_duplicates, 0x0010A498 */
    int32 allKeysBound();   /* screen_stack_all_keys_bound, 0x00119ABC */

    static void onWebEvent(ScreenStack *stack, int32 event, int32 value, int32 detail, int32 extra);   /* screen_stack_on_web_event, 0x0010888C */

    KHApp *app;                    /* +0x00 */
    KHApp *applet;                 /* +0x04 GUESS: name; the app as well: the constructor's second argument,
                                         stored first (+0x00 later); read for its IShell and IDisplay */
    TextTable *texts;              /* +0x08 the app's text table (KHApp.texts; screen_stack_get_text) */
    IDisplay *display;             /* +0x0c passed to the elements' draw methods (ui_element_draw); GUESS: the
                                         IDisplay */
    IGraphics *graphics;           /* +0x10 what the elements draw with (ui_element_draw, graphics_set_color) */
    AEERect *rect;                 /* +0x14 GUESS: name; the display's rectangle: every screen's size
                                         (screen_create) */
    WebRequest *webRequest;        /* +0x18 the current ranking or download request: the menu handler
                                         (screen_stack_handle_event) destroys the previous one and creates it, with
                                         screen_stack_on_web_event as its listener; 0 at creation, destroyed by
                                         screen_stack_destroy */
    IImage *frameImages[6];        /* +0x1c the corners of the framed text boxes (text_box_draw): left and
                                         right for style 1, 3 and 2 */
    UIList *screens;               /* +0x34 the open screens, by position */
    int32 depth;                   /* +0x38 how many screens are open */
    KeyOption *keyOptions;         /* +0x3c GUESS: name; the Controls screen's ring of key options
                                         (key_picker_setup), freed when the screen closes */
    UIList *keyTexts;              /* +0x40 the key glyphs "0" - "9", "*", "#" (wide), by the ids -1000 -
                                         -1011 (screen_stack_create; screen_stack_get_text) */
    UIElement *keyPickers[7];      /* +0x44 GUESS: name; the Controls screen's key pickers (ids 400 -
                                         406), one per Progress.controls[] entry (screen_stack_all_keys_bound) */
    int32 field_60;                /* +0x60 0 when screen_stack_handle_event starts a download for event
                                         100, else 1; the web reply handler (screen_stack_on_web_event) reads
                                         it */
    char *savedLevelName;          /* +0x64 GUESS: name; a copy of KHApp.pBufc4 made (string_replace)
                                         before pBufc8 replaces it for a download; 0 at creation */
};

struct WebRequest {
    WebRequest(int32 context, WebRequestListener listener);   /* web_request_create, 0x0010AF3C */

    ~WebRequest();   /* web_request_destroy, 0x0010C598 */

    void parseReply(WebRequest *request);   /* web_request_parse_reply, 0x00105734 */
    void download(char *fileName, int32 position, char *userId, int32 time);   /* web_request_download, 0x00106130 */
    void cancel(WebRequest *pending);   /* web_request_cancel, 0x00106354 */
    void freeBuffers(WebRequest *request);   /* web_request_free_buffers, 0x00107E48 */
    void postRankEx(char *userId, char *levelId, char *score, int32 time, int32 value);   /* web_request_post_rank_ex, 0x0010810C */
    void postRank(int32 state, char *userId, int32 score, char *levelId, int32 time, int32 value, char *text);   /* web_request_post_rank, 0x001082E0 */
    int32 downloadWriteFile(WebRequest *request, const char *name, uint32 size, const void *data);   /* download_write_file, 0x001093F8 */
    void notify(int32 event, int32 value, int32 detail, int32 extra);   /* web_request_notify, 0x00109534 */
    int32 downloadSaveFiles(WebRequest *request, const uint8 *bundle);   /* download_save_files, 0x0010A12C */

    static void read(WebRequest *request);   /* web_request_read, 0x00105E44 */
    static void retry(WebRequest *request);   /* web_request_retry, 0x001091FC */

    WebRequestListener listener;   /* +0x00 told about progress, replies and failures
                                         (screen_stack_on_web_event) */
    AEECallback callback;          /* +0x04 the IWeb's callback: pfnNotify = web_request_read */
    IWebResp *response;            /* +0x20 the response being read */
    int32 received;                /* +0x24 bytes received so far (the resume position) */
    char *data;                    /* +0x28 the data received */
    int32 dataSize;                /* +0x2c the size of data */
    int32 started;                 /* +0x30 set once the first part of the response was read */
    int32 retries;                 /* +0x34 retries so far (web_request_retry); -1 after the last */
    char *url;                     /* +0x38 the URL of the request */
    char *baseUrl;                 /* +0x3c a download's URL without its position */
    uint32 readCount;              /* +0x40 reads so far; progress is reported every 20 */
    int32 context;                 /* +0x44 passed to the listener (the screen stack) */
    int32 state;                   /* +0x48 0 new, 1 idle, 3 downloading, 4 rankex, or the rank state */
    KHApp *app;                    /* +0x4c */
    IFileMgr *fileMgr;             /* +0x50 created by web_request_download */
    IWeb *web;                     /* +0x54 */
    IShell *shell;                 /* +0x58 the app's (the retry timer) */
};

struct ScriptCommand {
    ScriptCommand();   /* script_command_create, 0x0010AFC4 */

    ~ScriptCommand();   /* script_command_destroy, 0x0010C620 */

    int32 run();   /* script_command_run, 0x00110924 */
    LevelObject *findObject(const char *name);   /* script_command_find_object, 0x00112E20 */
    void parse(int32 owner, char *text);   /* script_command_parse, 0x00115118 */

    int32 type;                    /* +0x00 by the command's name (script_command_parse, script_command_run);
                                         0x4c none */
    KHApp *app;                    /* +0x04 */
    int32 owner;                   /* +0x08 the object or screen whose script it is (0 for a sequence's);
                                         what a script's "ME" names (script_command_find_object) */
    LevelObject *object;           /* +0x0c the object it acts on, by name (script_command_find_object) */
    LevelObject *target;           /* +0x10 a second object */
    float value[2];                /* +0x14 floats (their bits): a speed, an angle, an amount, ... */
    int32 number[4];               /* +0x1c integers: a mode, a sound, an animation's user id (a hash),
                                         a colour 0xRRGGBB, a text box's rectangle, ... */
    uint32 hash;                   /* +0x2c a name's hash (string_hash): a text's parameter */
    int32 flag[4];                 /* +0x30 options, by command */
    char *text;                    /* +0x40 a text argument: a name, a condition, a list (freed by
                                         script_command_destroy) */
    float vector[3];               /* +0x44 floats (their bits): a position, an offset, a view */
};

struct ScriptSequence {
    ScriptSequence(char *text);   /* script_sequence_create, 0x0010B080 */

    ~ScriptSequence();   /* script_sequence_destroy, 0x0010C6B4 */

    int32 update(int32 now, int32 elapsed);   /* script_sequence_update, 0x0012289C */

    ScriptCommand * *commands;     /* +0x00 count commands */
    int32 *times;                  /* +0x04 count + 1 times (ms); the last one ends the sequence */
    int32 count;                   /* +0x08 */
    int32 elapsed;                 /* +0x0c ms since the sequence started */
    int32 next;                    /* +0x10 the next command to run */
};

struct ItemDrops {
    ItemDrops(float munnyPerPickup);   /* item_drops_create, 0x0010B014 */

    ~ItemDrops();   /* item_drops_destroy, 0x0010C66C */

    void getChances(float *chances);   /* item_drops_get_chances, 0x0010F244 */
    void spawnAround(float x, float y, float z);   /* item_drops_spawn_around, 0x0010FB90 */
    void spawn(float x, float y, float z, float heading, int32 signX, int32 signY, float spread, float minimum, float headingOffset);   /* item_drops_spawn, 0x0010FBF4 */
    int32 findFreeSlot();   /* item_drops_find_free_slot, 0x00112C18 */
    void findBalls();   /* item_drops_find_balls, 0x00112C44 */
    void showKind(ISwerveObject *item, int32 kind);   /* item_drops_show_kind, 0x0011F2BC */
    void update(int32 now, int32 elapsed);   /* item_drops_update, 0x001226E8 */

    KHApp *app;                    /* +0x00 GetAppInstance() at creation */
    int32 entities[10];            /* +0x04 the item shown in each slot: the objects "ball1" - "ball10" */
    uint8 kinds[10];               /* +0x2c 0: health +1.0, 1: MP +1, 2: munny */
    uint8 unknown_036[0x2];        /* +0x036 */
    int32 timeLeft[10];            /* +0x38 ms the item stays on the ground; 0 = free slot */
    float munnyPerPickup;          /* +0x60 a float (its bits): 1.0, or 2.0 when the region's field_120 >= 5 */
};

struct Progress {
    Progress(int32 skipSetup);   /* progress_create, 0x0010B4E4 */

    ~Progress();   /* progress_destroy, 0x0010C800 */

    void addExperience(int32 amount);   /* progress_add_experience, 0x0010CFC4 */
    void addHealth(float amount);   /* progress_add_health, 0x0010D074 */
    void addMagicPoints(int32 amount);   /* progress_add_magic_points, 0x0010D18C */
    void addMunny(int32 amount);   /* progress_add_munny, 0x0010D1E0 */
    int32 score();   /* progress_score, 0x0010E1F8 */
    void reset();   /* progress_reset, 0x0010F880 */
    void setDefaultControls();   /* progress_set_default_controls, 0x0010F8E8 */
    void newGame();   /* progress_new_game, 0x0010F9A4 */
    int32 fileExists(const char *name, int32 addExtension);   /* progress_file_exists, 0x00112A98 */
    int32 findFreeStatus();   /* progress_find_free_status, 0x00112D54 */
    int32 findRecord(const char *name, int32 *best, int32 *second);   /* progress_find_record, 0x00114120 */
    uint8 getStatus(const char *name);   /* progress_get_status, 0x00114198 */
    int32 *findVariable(const char *name);   /* progress_find_variable, 0x001146F0 */
    int32 readFile(const char *name, void *buffer, uint32 size);   /* progress_read_file, 0x0011B0CC */
    int32 load(const char *name);   /* progress_load, 0x0011B178 */
    int32 recordsLoad();   /* records_load, 0x0011B5F0 */
    void settingsLoad(const char *name);   /* settings_load, 0x0011B6F0 */
    uint32 saveReadByte(const uint8 *data, int32 *position);   /* save_read_byte, 0x0011DC9C */
    float saveReadFloat(const uint8 *data, int32 *position);   /* save_read_float, 0x0011DCE8 */
    int32 saveReadInt(const uint8 *data, int32 *position);   /* save_read_int, 0x0011DD34 */
    char *saveReadString(const uint8 *data, int32 *position);   /* save_read_string, 0x0011DD80 */
    void clearStates();   /* progress_clear_states, 0x0011E010 */
    int32 writeFile(const char *name, const void *data, uint32 size);   /* progress_write_file, 0x0011E574 */
    int32 save(const char *name);   /* progress_save, 0x0011E6B8 */
    int32 recordsSave();   /* records_save, 0x0011EA18 */
    int32 settingsSave(const char *name);   /* settings_save, 0x0011EAD4 */
    int32 setRecord(const char *name, int32 best, int32 downloaded);   /* progress_set_record, 0x0011FDDC */
    void setStatus(const char *name, int32 flag);   /* progress_set_status, 0x0011FEF4 */
    void setUserId(const char *userId);   /* progress_set_user_id, 0x001200AC */
    void setVariable(const char *name, int32 value);   /* progress_set_variable, 0x00120120 */
    void addPlayTime();   /* progress_add_play_time, 0x001216C4 */
    void saveWriteByte(uint8 byte, uint8 *data, int32 *position);   /* save_write_byte, 0x00124674 */
    void saveWriteFloat(float value, uint8 *data, int32 *position);   /* save_write_float, 0x001246B4 */
    void saveWriteInt(int32 value, uint8 *data, int32 *position);   /* save_write_int, 0x001246F4 */
    int32 saveWriteString(const char *text, uint8 *data, int32 *position);   /* save_write_string, 0x00124734 */

    uint8 statusFlags[100];        /* +0x000 one byte per status text (GUESS: names) */
    char *statusTexts[100];        /* +0x064 named status texts, for example "Out of magic" while magicPoints is
                                         0; set and cleared by progress_set_status */
    int32 variableValues[100];     /* +0x1f4 GUESS: names; the level script's variables (setVar, incVar, decVar,
                                         ifVar): their values (progress_find_variable, progress_set_variable) */
    char *variableNames[100];      /* +0x384 and their names; 0 = free slot */
    float health;                  /* +0x514 GUESS: a float (its bits); refilled from maximumHealth */
    float maximumHealth;           /* +0x518 GUESS: a float (its bits); +1.0f by a level reward of type 1 */
    float gaugeFullHealth;         /* +0x51c GUESS: name; a float (its bits), 9.0 at the start: the maximum
                                         health that fills the whole gauge (hud_draw_gauge) */
    float lowHealth;               /* +0x520 GUESS: name; a float (its bits), 2.0 at the start: below it the
                                         player's gauge blinks red (hud_draw_gauge) */
    int32 magicPoints;             /* +0x524 MP: progress_add_magic_points, 0..maximumMagicPoints */
    int32 maximumMagicPoints;      /* +0x528 */
    int32 munny;                   /* +0x52c the currency: progress_add_munny; spent in shops */
    int32 levelRewardTwoCount;     /* +0x530 GUESS: meaning (a stat level?); 1 at the start, +1 by a level
                                         reward of type 2 */
    int32 levelRewardThreeCount;   /* +0x534 GUESS: meaning (a stat level?); 1 at the start, +1 by a level
                                         reward of type 3 */
    int32 experience;              /* +0x538 progress_add_experience */
    ProgressLevel levels[10];      /* +0x53c the level-ups of levels 0-8 (progress_add_experience), and
                                         levels[9] (+0x584): GUESS, a tenth entry nothing reads - 500 and 0 for
                                         a new game (progress_new_game), its experience also set by the
                                         script's setLevelUp of level 9. Until 2026-11-03 this was levels[9]
                                         followed by field_584 and unknown_588[4]; split them again if a
                                         reader of +0x584 / +0x588 turns up. */
    int32 level;                   /* +0x58c 0-9; no level-ups after 9 */
    char *userId;                  /* +0x590 GUESS: name; the online user id (the web requests'
                                         uid=), set once by progress_set_user_id */
    int32 soundVolume;             /* +0x594 GUESS: name; the sound effects' volume: 40 at creation, the
                                         menu (screen_stack_handle_event) cycles it through 20, 40, 60 and 0;
                                         set on the app's effects (KHApp.effects) with sound_set_set_volume,
                                         and an effect plays (sound_set_play) only while it is above 0; saved
                                         with the settings */
    int32 musicVolume;             /* +0x598 GUESS: name; the music's volume: 40 at creation, cycled the
                                         same way; set with sound_set_set_volume on the context's two sound
                                         sets, a level's and the training's music; saved with the settings */
    int32 spells[3];               /* +0x59c 0 at the start; set for each spell the player has (GUESS: names);
                                         character_on_key casts only those */
    int32 showEnemyHealth;         /* +0x5a8 GUESS: name (a fourth ability after the spells, a "scan"); 1
                                         after a reset (progress_new_game); when set, an enemy that is hit shows
                                         its health in the HUD (enemy_hopper_turn, enemy_turn); saved as '0'/'1'
                                         */
    int32 field_5ac;               /* +0x5ac 0 at the start */
    int32 field_5b0;               /* +0x5b0 0 at the start */
    int32 field_5b4;               /* +0x5b4 0 at the start; GUESS: a count of items that refill half the MP
                                         (the Magic key with no MP, after field_5b8) */
    int32 field_5b8;               /* +0x5b8 0 at the start; GUESS: a count of items that refill all of it */
    AECHAR *collectablesText;      /* +0x5bc script setCollectables: the collectables' name */
    int32 collectables;            /* +0x5c0 and their number */
    int32 playTime;                /* +0x5c4 GUESS: name; the time played, in seconds: 0 at creation;
                                         progress_add_play_time adds the seconds since app->dwStartTimeMS;
                                         sent as the time (t=) of the ranking and download requests; saved
                                         with the settings */
    int32 launchCount;             /* +0x5c8 GUESS: name; 1 at creation; +1 when the settings are loaded
                                         with app->bStarted set (settings_load, which clears it), so once per
                                         launch; sent as the ranking's u1= value; saved with the settings */
    int32 controls[7];             /* +0x5cc the Controls key bindings (BREW key codes): Forwards, Backwards,
                                         Left, Right, Action, Status, Magic; a text's "#UP", "#DOWN", "#LEFT",
                                         "#RIGHT", "#ACTION", "#INV", "#MAGIC" (text_expand_key_names) */
    int32 softKeys[2];             /* +0x5e8 the keys that act as the left and the right soft key (screen_handle_key):
                                         AVK_SOFT1 and AVK_SOFT2, swapped when the text 0x052F918F exists */
    char *recordNames[25];         /* +0x5f0 GUESS: names; the saved records' names (a level's, KHApp.pBufc4);
                                         0 or "" when free (progress_find_record, progress_set_record) */
    ProgressRecord records[25];    /* +0x654 their values */
    int32 summaryPending;          /* +0x71c GUESS: name; set when the level's summary (event 0x75) saves
                                         the game, so that after a suspend (app_tick) the summary opens
                                         again; saved as '0'/'1' */
    int32 levelLoaded;             /* +0x720 GUESS: name; 1 once the level file is loaded (game_create),
                                         0 after a reset and a finished download (screen_stack_on_web_event);
                                         saved */
    KHApp *app;                    /* +0x724 the app it belongs to */
    uint8 *saveCopy;               /* +0x728 GUESS: name; the last saved game, 0x800 bytes (progress_save
                                         copies it there), which the loader progress_load reads with no file
                                         name */
};

struct Animations {
    Animations();   /* animations_create, 0x0010B804 */

    ~Animations();   /* animations_destroy, 0x0010C9DC */

    void dropMissing();   /* animations_drop_missing, 0x0010E94C */
    int32 releaseControllers();   /* animations_release_controllers, 0x0010E9BC */
    int32 findFreeSlot();   /* animations_find_free_slot, 0x00112D28 */
    int32 animate();   /* animations_animate, 0x00113340 */
    int32 getDuration(int32 index);   /* animations_get_duration, 0x001135B8 */
    int32 find(int32 userId);   /* animations_find, 0x001137A4 */
    uint8 getPriority(int32 index);   /* animations_get_priority, 0x00113CD4 */
    uint8 getState(int32 index);   /* animations_get_state, 0x001141F4 */
    int32 rewind(int32 index);   /* animations_rewind, 0x001148A8 */
    int32 finish(int32 index);   /* animations_finish, 0x001148C8 */
    void setScene(ISwerveObject *scene);   /* animations_set_scene, 0x00118640 */
    int32 play(int32 index, int32 loop);   /* animations_play, 0x0011D104 */
    void reset();   /* animations_reset, 0x0011E0FC */
    int32 setPosition(int32 index, int32 position);   /* animations_set_position, 0x0011FCC4 */
    void setPriority(int32 index, uint8 priority);   /* animations_set_priority, 0x0011FDBC */
    void setSpeed(int32 index, float speed);   /* animations_set_speed, 0x0011FED8 */
    void stop(int32 index, int32 immediately);   /* animations_stop, 0x001204B0 */
    void addFromScene(ISwerveObject *object);   /* animations_add_from_scene, 0x0012088C */
    void update(int32 worldTime, int32 elapsed, int32 animate);   /* animations_update, 0x00123C24 */

    KHApp *app;                    /* +0x000 GetAppInstance() at creation */
    ISwerveObject *world;          /* +0x004 GUESS: the scene's World; controllers are found in it (Find);
                                         animations_drop_missing uses KHApp.pObj6c instead */
    int32 elapsed;                 /* +0x008 ms since the last update (animations_update) */
    int32 worldTime;               /* +0x00c the time the controllers are set at (animations_update) */
    int32 userIds[100];            /* +0x010 the controllers' user ids (animations_find); -1 = free slot */
    int32 durations[100];          /* +0x1a0 the longest keyframe sequence of each controller
                                         (animations_get_duration) */
    uint8 states[100];             /* +0x330 0 free (animations_reset); 1 added, never played (stopped at the
                                         next update); 2 playing once (becomes 4 at its end); 3 looping; 4 stopped
                                         or finished (animations_stop, animations_finish, animations_update) */
    uint8 priorities[100];         /* +0x394 2 when added; on a character's animation channel a new animation
                                         replaces the playing one only when its priority is not lower
                                         (character_play_animation) */
    float speeds[100];             /* +0x3f8 floats (their bits), 1.0 when added (animations_set_speed) */
    int32 positions[100];          /* +0x588 where each one plays from: 0, or its last frame when its speed is
                                         not above 0 */
    ISwerveObject * *controllers;  /* +0x718 100 controllers, found by user id when first played; 0 until then
                                         and after animations_release_controllers */
};

struct CollisionShape {
    CollisionShape();   /* collision_shape_create, 0x0010B9B4 */

    ~CollisionShape();   /* collision_shape_destroy, 0x0010CC9C */

    int32 turnDirection(float x1, float y1, float x2, float y2, float heading);   /* collision_shape_turn_direction, 0x00113DA4 */
    void setup(ISwerveObject *node, char *text);   /* collision_shape_setup, 0x00118ED8 */
    uint32 allows(float x, float y, float z, float radius, float height);   /* collision_shape_allows, 0x00119D58 */
    int32 polyContains(float x, float y);   /* collision_shape_poly_contains, 0x0011D168 */
    void updateBounds();   /* collision_shape_update_bounds, 0x00121AB0 */

    int32 kind;                    /* +0x00 1 "inner", 2 "outer" */
    int32 form;                    /* +0x04 3 circle, 4 cylinder, 5 cuboid, 6 rect, 7 sphere, 8 poly */
    float position[3];             /* +0x08 floats (their bits): the entity's position
                                         (node_get_world_position) */
    float minimum[3];              /* +0x14 floats: the box around it */
    float maximum[3];              /* +0x20 floats */
    float radius;                  /* +0x2c a float (its bits) */
    float height;                  /* +0x30 a float (its bits); level_object_get_height */
    KHApp *app;                    /* +0x34 GetAppInstance() at creation */
    float *vertices;               /* +0x38 floats, 3 per vertex (a "poly", or the 4 corners of a cuboid or
                                         "rect": minimum x and y, maximum x minimum y, maximum x and y, minimum
                                         x maximum y, counter-clockwise, so `clockwise` stays 0); its edges are
                                         what collision_shape_turn_direction tests */
    int32 vertexCount;             /* +0x3c */
    int32 clockwise;               /* +0x40 a "poly": the entity's "Clockwise" tag */
    ISwerveObject * *vertexEntities; /* +0x44 a "poly": the entities named "%dtransform", one per vertex;
                                         released by collision_shape_destroy */
};

struct TextStyle {
    TextStyle(int32 type);   /* text_style_create, 0x0010BA08 */

    int32 type;                    /* +0x00 0 a round-cornered box, 1-3 framed (blue, red, orange), 5 scrolls */
    uint32 alignment;              /* +0x04 of its lines (text_line_draw); bit 0x20 lines from the top, 0x10
                                         from the bottom, else centred (text_box_layout); 9 by default */
    int32 horizontalMargin;        /* +0x08 6 (15 framed) */
    int32 verticalMargin;          /* +0x0c 4 (6 framed) */
    int32 lineSpacing;             /* +0x10 0 */
    uint16 font;                   /* +0x14 AEE_FONT_NORMAL (0x8000) */
    uint8 unknown_016[0x2];        /* +0x016 */
    uint32 fillColor;              /* +0x18 the box's secondary colour (its background) */
    uint32 primaryColor;           /* +0x1c the box's primary colour (the text, the outline) */
    uint32 borderColor;            /* +0x20 */
    uint8 autoSize;                /* +0x24 the box takes the height of its text (text_box_set_text) */
    uint8 unknown_025[0x3];        /* +0x025 */
};

struct Intro {
    Intro(int32 atTitle, int32 *error);   /* intro_create, 0x0010BB2C */

    ~Intro();   /* intro_destroy, 0x0010CD2C */

    void findAnimations();   /* intro_find_animations, 0x00112B4C */
    void start();   /* intro_start, 0x001195F8 */
    void onKey(int32 key);   /* intro_on_key, 0x0011A7DC */
    void loadScene(int32 *error);   /* intro_load_scene, 0x0011B890 */
    void update(int32 worldTime, int32 elapsed, int32 *error);   /* intro_update, 0x001241A8 */

    int32 running;                 /* +0x00 0 at creation; intro_update does nothing until it is set */
    KHApp *app;                    /* +0x04 GetAppInstance() at creation */
    ISwerveObject *character;      /* +0x08 GUESS: name; the title's character ("character.grp", loaded into
                                         characterGroup by intro_load_scene); 0 at creation */
    ISwerveObject *characterGroup; /* +0x0c the group 0x3E11FC00 of "intro.m3g" it stands in */
    int32 animation;               /* +0x10 stage 1's animation (an Animations index) */
    int32 timelineAnimations[11];  /* +0x14 stage 2's animations */
    int32 starts[11];              /* +0x40 when each of them starts (ms into stage 2) */
    int32 ends[11];                /* +0x6c when each ends */
    int32 time;                    /* +0x98 ms since the stage started */
    int32 stage;                   /* +0x9c 0, 1, 2 */
    int32 menuOpened;              /* +0xa0 stage 2 has opened the title menu */
};

struct TextTable {
    TextTable();   /* text_table_create, 0x0010BE14 */

    ~TextTable();   /* text_table_destroy, 0x0010CDA4 */

    int32 getText(int32 textId, char **text);   /* text_table_get_text, 0x0011421C */
    void getWideText(int32 textId, AECHAR **text);   /* text_table_get_wide_text, 0x00114774 */

    KHApp *app;                    /* +0x00 */
    ISwerveObject *source;         /* +0x04 the last object of "language.m3g" (m3g_load_last_object),
                                         released by text_table_destroy */
};

struct UIList {
    UIList(int32 capacity, int32 growBy);   /* list_create, 0x0010BE6C */

    ~UIList();   /* list_destroy, 0x0010CDD8 */

    int32 getEntry(int32 index);   /* list_get_entry, 0x00107EA4 */
    int32 findEntry(int32 id);   /* list_find_entry, 0x001080C8 */
    int32 setEntry(int32 id, int32 entry);   /* list_set_entry, 0x001090FC */
    void removeEntry(int32 id);   /* list_remove_entry, 0x00109380 */

    int32 count;                   /* +0x00 number of entries */
    int32 *ids;                    /* +0x04 one id per entry (the key pickers have ids 400-406) */
    int32 *entries;                /* +0x08 the entries, usually UIElement pointers */
    int32 capacity;                /* +0x0c room in both arrays */
    int32 growBy;                  /* +0x10 how much list_set_entry grows them by when they are full */
};

struct SoundSet {
    SoundSet(char **names, int32 count, int32 fromMemory);   /* sound_set_create, 0x0010BEC4 */

    ~SoundSet();   /* sound_set_destroy, 0x0010CE08 */

    int32 play(int32 index);   /* sound_set_play, 0x00108F28 */
    int32 loadFile(const char *fileName, int32 index);   /* sound_set_load_file, 0x00109780 */
    int32 setVolume(int32 volume);   /* sound_set_set_volume, 0x0010A03C */
    int32 stop();   /* sound_set_stop, 0x0010A0D0 */
    int32 loop(int32 index);   /* sound_set_loop, 0x0011BB58 */

    KHApp *app;                    /* +0x00 GetAppInstance() at creation */
    SoundEntry * *entries;         /* +0x04 `count` entries */
    void * *data;                  /* +0x08 with sound_set_create's last argument set: each file's
                                         contents (sound_set_load_file), played from memory (MMD_BUFFER), or 0
                                         where the load failed (played from the file); 0 otherwise */
    int32 count;                   /* +0x0c */
    uint8 unknown_010[0x1c];       /* +0x010 */
    int32 current;                 /* +0x2c the sound last started (sound_set_play); -1 at creation and
                                         after sound_set_stop */
    int32 volume;                  /* +0x30 the sounds' volume (sound_set_set_volume); 50 at creation */
};

struct SoundEntry {
    static int32 onNotify(SoundEntry *entry, AEEMediaCmdNotify *notify);   /* sound_entry_on_notify, 0x0011BB00 */

    IMedia *media;                 /* +0x00 */
    int32 looping;                 /* +0x04 GUESS: name; set by sound_set_loop, which registers
                                         sound_entry_on_notify to play it again each time it ends; 0 at
                                         creation and after sound_set_stop */
    int32 volume;                  /* +0x08 the MM_PARM_VOLUME it plays at: the set's when started; 50 at
                                         creation */
};

struct AppContext {
    AppContext(int32 *error);   /* app_context_create, 0x0010C218 */

    ~AppContext();   /* app_context_destroy, 0x0010CEE4 */

    float stringToFloat(char *text);   /* string_to_float, 0x0010D4DC */
    AECHAR *stringToWide(char **text, AECHAR **wide);   /* string_to_wide, 0x0010E210 */
    int32 scriptParseLines(char *text, ScriptCommand ***commands, int32 owner);   /* script_parse_lines, 0x0010EEFC */
    int32 stringRemovePrefix(const char *prefix, char *text, char *out);   /* string_remove_prefix, 0x0010EFD4 */
    int32 filesRemoveByPrefix(const char *prefix);   /* files_remove_by_prefix, 0x0010FAA8 */
    int32 stringSplit(char *text, char *separator, char **parts, int32 maxParts);   /* string_split, 0x00110084 */
    int32 scriptRunIfBlock(int32 *index, int32 holds, ScriptCommand **commands);   /* script_run_if_block, 0x001106A0 */
    int32 scriptRun(int32 count, ScriptCommand **commands);   /* script_run, 0x001108AC */
    void bindScreen();   /* app_context_bind_screen, 0x001132A8 */
    float directionTo(float x1, float y1, float x2, float y2);   /* direction_to, 0x00113374 */
    uint32 stringHash(const char *text);   /* string_hash, 0x00113654 */
    float vectorLength(float *vector);   /* vector_length, 0x001137D4 */
    float vectorLength3(float x, float y, float z);   /* vector_length3, 0x00113820 */
    float *randomFloats(int32 count);   /* random_floats, 0x00113CFC */
    void vectorNormalize(float *vector);   /* vector_normalize, 0x0011442C */
    int32 userParameterGetText(ISwerveObject *object, int32 id, char **text);   /* user_parameter_get_text, 0x0011448C */
    int32 userParameterGetText2(ISwerveObject *object, int32 id, char **text);   /* user_parameter_get_text_2, 0x00114520 */
    void userParameterGetFloat(ISwerveObject *node, int32 id, float *value);   /* user_parameter_get_float, 0x001145B4 */
    void userParameterGetInt(ISwerveObject *node, int32 id, int32 *value);   /* user_parameter_get_int, 0x00114610 */
    void nodeGetWorldPosition(float *position, ISwerveObject *node);   /* node_get_world_position, 0x001147EC */
    int32 nodeHasTag(ISwerveObject *node, const char *tag);   /* node_has_tag, 0x00119B0C */
    ISwerveObject *addObject(const char *name, ISwerveObject *group, int32 addAnimations, int32 duplicate);   /* app_context_add_object, 0x0011AE04 */
    ISwerveObject *m3gLoadLastObject(const char *name);   /* m3g_load_last_object, 0x0011B518 */
    ISwerveObject *m3gLoadWorld(const char *name);   /* m3g_load_world, 0x0011BA0C */
    void wrapAngle(float *angle);   /* wrap_angle, 0x0011CB34 */
    int32 playMusic(char *fileName, int32 loop);   /* app_context_play_music, 0x0011CFDC */
    void runObjectScript(uint32 objectName, int32 parameter);   /* app_context_run_object_script, 0x0011D040 */
    void textExpandKeyNames(char **text);   /* text_expand_key_names, 0x0011ED3C */
    void cameraSetPerspective(float fovy, float aspect, float nearZ, float farZ);   /* camera_set_perspective, 0x0011F540 */
    void setMusic(int32 music);   /* app_context_set_music, 0x0012031C */
    void stopMusic();   /* app_context_stop_music, 0x00120450 */
    char *stringReplace(const char *text, char **slot);   /* string_replace, 0x001204F0 */
    void removeObject(ISwerveObject *object, ISwerveObject *group, int32 dropAnimations);   /* app_context_remove_object, 0x00121584 */

    int32 music;                   /* +0x00 GUESS: name; the music playing, MUSIC_*
                                         (app_context_set_music, app_context_stop_music); MUSIC_NONE at
                                         creation */
    SoundSet *sounds[2];           /* +0x04 two sound sets (sound_set_create's kind, destroyed by
                                         sound_set_destroy); the Options screen sets their volume
                                         (sound_set_set_volume, Progress +0x598) */
    KHApp *app;                    /* +0x0c */
    ISwerveObject *transform;      /* +0x10 a Swerve Transform (ISwerve::CreateObject) */
};

struct KHApp {
    int32 restartTimer();   /* app_restart_timer, 0x0010A080 */
    void gamePause();   /* game_pause, 0x0010A124 */
    void update();   /* app_update, 0x0010EA64 */
    void loadLevel();   /* app_load_level, 0x0010EDEC */
    void resume();   /* app_resume, 0x0011E154 */
    int32 pause(int32 cancelTimer);   /* app_pause, 0x0012056C */

    static void tick(KHApp *app);   /* app_tick, 0x001242B4 */

    AEEApplet a;                   /* +0x00 BREW applet header (SDK) */
    SwerveGlobals *pSwerveGlobals; /* +0x20 owned by swv21brew: swv_NewSwerve (0x01039df4) allocates the
                                            engine's globals and stores them here (GetAppInstance()+0x20) */
    AEEDeviceInfo devInfo;         /* +0x24 ISHELL_GetDeviceInfo target (kh_OnAppStart) */
    ISwerve *pSwerve;              /* +0x64 ISHELL_CreateInstance(AEECLSID_SWERVE); released in kh_OnAppStop */
    ISwerveTarget *pSwerveTarget;  /* +0x68 Graphics3D: pSwerve->CreateObject(SWV_GRAPHICS3D, &...);
                                            released in kh_OnAppStop */
    ISwerveObject *pObj6c;         /* +0x6c the scene's World (GUESS; its calls are World slots: Find,
                                            Get/SetActiveCamera, Get/SetBackground; animations_drop_missing
                                            looks the animations' user ids up in it); released in kh_OnAppStop;
                                            framebuffer binding is skipped when it is NULL */
    IDIB *pScreenDIB;              /* +0x70 device bitmap QueryInterface(AEECLSID_DIB) */
    AEERect rcView;                /* +0x74 {0, 0, devInfo.cxScreen, devInfo.cyScreen} */
    uint32 lastFrameTime;          /* +0x7c GUESS: names; aee_GetUpTimeMS at the previous frame
                                            (app_update) */
    uint32 frameTime;              /* +0x80 aee_GetUpTimeMS at this frame */
    uint32 gameTime;               /* +0x84 GUESS: the sum of the frames' elapsed times */
    uint32 elapsed;                /* +0x88 ms since the previous frame, at most 200 (hud_draw, the
                                            game's update) */
    int32 field_8c;                /* +0x8c set to 0x1e or a computed value at the end of kh_OnAppStart */
    int32 nErr;                    /* +0x90 GUESS: start-up error code; every init step is skipped
                                            once it is non-zero, and key releases are ignored */
    AppContext *context;           /* +0x94 GUESS: name; the object most functions take first
                                            (app_context_create, app_context_destroy) */
    TextTable *texts;              /* +0x98 the game's texts (text_table_create, text_table_destroy) */
    Animations *animations;        /* +0x9c the scene's animations; created by animations_create,
                                            destroyed by animations_destroy */
    Intro *intro;                  /* +0xa0 the opening sequence (intro_create), destroyed by
                                            intro_destroy */
    Game *pGame;                   /* +0xa4 the game; receives key releases (kh_OnKeyRelease);
                                            destroyed by 0x10c2c4 */
    Progress *progress;            /* +0xa8 the player's progress (munny, experience, level, controls);
                                            created by 0x10b4e4; EVT_APP_MESSAGE handled only while set */
    uint32 field_ac;               /* +0xac GUESS: meaning; aee_GetUpTimeMS when app_tick last turned the
                                            backlight on (every 250 ms) */
    uint32 dwStartTimeMS;          /* +0xb0 aee_GetTimeMS() at EVT_APP_START */
    uint32 bStarted;               /* +0xb4 GUESS: set to 1 at EVT_APP_START; the settings loader
                                            (settings_load) counts a launch (Progress launchCount) and
                                            clears it */
    uint32 bSuspended;             /* +0xb8 GUESS: set to 1 at EVT_APP_SUSPEND */
    SoundSet *effects;             /* +0xbc GUESS: name; the game's 13 sound effects (game_create): 0
                                            sora_jump, 1 sora_hit, 2 enemy_hit, 3 sora_swipe, 4 bad, 5 good, 6
                                            keyblade, 7 explode, 8 water, 9 thud, 10 transition, 11
                                            magic_alert, 12 magic_cast (sound_set_play) */
    SoundSet *levelSounds;         /* +0xc0 GUESS: name; the level's sounds (the script's loadSounds) */
    char *pBufc4;                  /* +0xc4 a heap string (string_replace; freed in kh_OnAppStop): the
                                            level's name ("training", a progress record's name) */
    char *pBufc8;                  /* +0xc8 a heap string (string_replace; freed in kh_OnAppStop): the
                                            script summary's level name, copied to pBufc4 */
    uint32 field_cc;               /* +0xcc the request the next tick carries out (app_tick): 1 the
                                            opening, 2 a new game, 3 the next level, 4 a save, 7 a saved game,
                                            0xd quit, 0xe - 0x10 "Loading" first; 5 paused (app_pause) */
    ScreenStack *screens;          /* +0xd0 the open screens (menus); created by screen_stack_create(0,
                                            pMe), destroyed by screen_stack_destroy.
                                            screen_stack_handle_event handles its events */
    Hud *hud;                      /* +0xd4 the in-game HUD (hud_create); cleared when its screen is
                                            closed (screen_stack_close_top) */
    float fpStatus;                /* +0xd8 GUESS: soft-float status word (what a compiler fplib keeps in a
                                            static). Address returned by kh_GetFpStatusPtr; read by
                                            kh.mod's double->float at 0x12479c (tests bit 0x800). */
    int32 errnoValue;              /* +0xdc the C library's errno (set_errno, kh_GetErrnoPtr); GUESS: kept here as
                                            BREW modules have no writable statics */
};

/* ---- the fdlibm routines of the module (the C library's acos, sin, cos, sqrt), see math.cpp ---- */
namespace Math {
    double acos(double x);   /* math_acos, 0x0010041C */
    double cos(double x);   /* math_cos, 0x001007F4 */
    double sin(double x);   /* math_sin, 0x001008D0 */
    double sqrt(double x);   /* math_sqrt, 0x001009B8 */
    double kernelCos(double x, double y);   /* math_kernel_cos, 0x00100A58 */
    double polynomial(const double *table, int32 count, double x);   /* math_polynomial, 0x00100C2C */
    int32 remPio2(double x, double *y);   /* math_rem_pio2, 0x00100D88 */
    double kernelSin(double x, double y, int32 tail);   /* math_kernel_sin, 0x00101268 */
    float cosf(float angle);   /* float_cos, 0x0010ED40 */
    float sinf(float angle);   /* float_sin, 0x001202F4 */
    float sqrtf(float value);   /* float_sqrt, 0x00120308 */
}

/* ---- the BREW glue (AEEModGen.c / AEEAppGen.c and the applet's event handlers), see brew_glue.cpp ---- */
extern "C" int32 AEEMod_Load(IShell *pIShell, AEEHelperFuncs *ph, IModule **ppMod);   /* 0x00100000 */
int32 engine_memory_set_caching(ISwerve *swerve, int32 mode);   /* 0x00100028 */
uint32 AEEApplet_AddRef(IApplet *po);   /* 0x00101744 */
boolean AEEApplet_HandleEvent(IApplet *po, AEEEvent evt, uint16 wParam, uint32 dwParam);   /* 0x00101758 */
boolean AEEApplet_New(int16 nIn, AEECLSID clsID, IShell *pIShell, IModule *pIModule, IApplet **ppobj, AEEHANDLER pAppHandleEvent, PFNFREEAPPDATA pFreeAppData);   /* 0x00101760 */
uint32 AEEApplet_Release(IApplet *po);   /* 0x00101898 */
int32 AEEClsCreateInstance(AEECLSID ClsId, IShell *pIShell, IModule *po, void **ppObj);   /* 0x0010191C */
uint32 AEEMod_AddRef(IModule *po);   /* 0x00101984 */
int32 AEEMod_CreateInstance(IModule *po, IShell *pIShell, AEECLSID ClsId, void **ppObj);   /* 0x00101998 */
void AEEMod_FreeResources(IModule *po, IHeap *ph, IFileMgr *pfm);   /* 0x001019C8 */
uint32 AEEMod_Release(IModule *po);   /* 0x001019CC */
int32 AEEStaticMod_New(int16 nSize, IShell *pIShell, AEEHelperFuncs *ph, IModule **ppMod, PFNMODCREATEINST pfnMC, PFNFREEMODDATA pfnMF);   /* 0x00101A18 */
void kh_show_error(KHApp *app, int32 error);   /* 0x0010D3A4 */
boolean kh_HandleEvent(KHApp *pMe, AEEEvent eCode, uint16 wParam, uint32 dwParam);   /* 0x0010E060 */
void kh_OnAppStop(KHApp *pMe);   /* 0x001127E0 */
void kh_OnAppStart(KHApp *pMe);   /* 0x00119678 */
void kh_OnKey(KHApp *pMe, AEEEvent eCode, uint16 wParam, uint32 dwParam);   /* 0x0011A804 */
void kh_OnKeyRelease(void *pGame, uint16 wParam);   /* 0x0011AA6C */

#endif /* KH_MOD_HPP */
