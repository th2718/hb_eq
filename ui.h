#ifndef UI_H
#define UI_H

#include <gtk/gtk.h>
#include "filter.h"

static void on_slider_changed(GtkRange *range, gpointer user_data);
void activate(GtkApplication *app, gpointer user_data);

#endif
