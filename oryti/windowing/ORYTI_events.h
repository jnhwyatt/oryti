/*
 *  Copyright (C) 2005-2023 Team Oryti
 *  This file is part of Oryti - https://oryti.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "Resolution.h"
#include "input/keyboard/ORYTI_keyboard.h"

/* Event enumerations */
typedef enum
{
  ORYTI_NOEVENT = 0, /* Unused (do not remove) */
  ORYTI_KEYDOWN, /* Keys pressed */
  ORYTI_KEYUP, /* Keys released */
  ORYTI_KEYCOMPOSING_COMPOSING, /* A composed key (sequence) is under processing */
  ORYTI_KEYCOMPOSING_FINISHED, /* A composed key is finished */
  ORYTI_KEYCOMPOSING_CANCELLED, /* A composed key is cancelled */
  ORYTI_MOUSEMOTION, /* Mouse moved */
  ORYTI_MOUSEBUTTONDOWN, /* Mouse button pressed */
  ORYTI_MOUSEBUTTONUP, /* Mouse button released */
  ORYTI_QUIT, /* User-requested quit */
  ORYTI_VIDEORESIZE, /* User resized video mode */
  ORYTI_SCREENCHANGE, /* Window moved to a different screen */
  ORYTI_VIDEOMOVE, /* User moved the window */
  ORYTI_MODECHANGE, /* Video mode must be changed */
  ORYTI_TOUCH,
  ORYTI_BUTTON, /* Button (remote) pressed */
  ORYTI_SETFOCUS,
  ORYTI_USEREVENT,

  ORYTI_MAXEVENT = 256 /* ORYTI_EventType is represented as uchar */
} ORYTI_EventType;

/* Keyboard event structure */
typedef struct ORYTI_KeyboardEvent {
	ORYTI_keysym keysym;
} ORYTI_KeyboardEvent;

/* Mouse motion event structure */
typedef struct ORYTI_MouseMotionEvent {
	uint16_t x, y;	/* The X/Y coordinates of the mouse */
} ORYTI_MouseMotionEvent;

/* Mouse button event structure */
typedef struct ORYTI_MouseButtonEvent {
	unsigned char button;	/* The mouse button index */
	uint16_t x, y;	/* The X/Y coordinates of the mouse at press time */
} ORYTI_MouseButtonEvent;

/* The "window resized" event
   When you get this event, you are responsible for setting a new video
   mode with the new width and height.
 */
typedef struct ORYTI_ResizeEvent {
  int width; /* New width */
  int height; /* New height */
  double scale; /* Scaling factor */
} ORYTI_ResizeEvent;

typedef struct ORYTI_MoveEvent {
	int x;		/* New x position */
	int y;		/* New y position */
} ORYTI_MoveEvent;

typedef struct ORYTI_ScreenChangeEvent
{
  unsigned int screenIdx; /* The screen index */
} ORYTI_ScreenChangeEvent;

struct ORYTI_ModeChangeEvent
{
  RESOLUTION res;
};

/* The "quit requested" event */
typedef struct ORYTI_QuitEvent {
} ORYTI_QuitEvent;

/* A user-defined event type */
typedef struct ORYTI_UserEvent {
	int code;	/* User defined event code */
	void *data1;	/* User defined data pointer */
	void *data2;	/* User defined data pointer */
} ORYTI_UserEvent;

/* Multimedia keys on keyboards / remotes are mapped to APPCOMMAND events */
typedef struct ORYTI_AppCommandEvent {
  unsigned int action; /* One of ACTION_... */
} ORYTI_AppCommandEvent;

/* Mouse motion event structure */
typedef struct ORYTI_TouchEvent {
  int action;           /* action ID */
  float x, y;           /* The X/Y coordinates of the mouse */
  float x2, y2;         /* Additional X/Y coordinates */
  float x3, y3;         /* Additional X/Y coordinates */
  int pointers;         /* number of touch pointers */
} ORYTI_TouchEvent;

typedef struct ORYTI_SetFocusEvent {
	int x;		/* x position */
	int y;		/* y position */
} ORYTI_SetFocusEvent;

/* Button event structure */
typedef struct ORYTI_ButtonEvent
{
  uint32_t button;
  uint32_t holdtime;
} ORYTI_ButtonEvent;

/* General event structure */
typedef struct ORYTI_Event {
  uint8_t type;
  union
  {
    ORYTI_KeyboardEvent key;
    ORYTI_MouseMotionEvent motion;
    ORYTI_MouseButtonEvent button;
    ORYTI_ResizeEvent resize;
    ORYTI_MoveEvent move;
    ORYTI_ModeChangeEvent mode;
    ORYTI_QuitEvent quit;
    ORYTI_UserEvent user;
    ORYTI_AppCommandEvent appcommand;
    ORYTI_TouchEvent touch;
    ORYTI_ButtonEvent keybutton;
    ORYTI_SetFocusEvent focus;
    ORYTI_ScreenChangeEvent screen;
  };
} ORYTI_Event;

