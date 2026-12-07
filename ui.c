#include "ui.h"

static void on_slider_changed(GtkRange *range, gpointer user_data){
	hbEQ *eq = (hbEQ *)user_data;
	double value = gtk_range_get_value(range);
	atomic_store(&eq->dBgain, value);
}

void activate(GtkApplication *app, gpointer user_data){
	GtkWidget *window = gtk_application_window_new(app);
	gtk_window_set_title(GTK_WINDOW(window), "HB_EQ");
	gtk_window_set_default_size(GTK_WINDOW(window), 200, 400);

	GtkWidget *dBscale = gtk_scale_new_with_range(GTK_ORIENTATION_VERTICAL, -6.0, 6.0, 0.2);
	gtk_range_set_value(GTK_RANGE(dBscale), 3.0);
	gtk_range_set_inverted(GTK_RANGE(dBscale), TRUE);
	gtk_scale_set_draw_value(GTK_SCALE(dBscale), TRUE);

	gtk_widget_set_margin_top(dBscale, 20);
	gtk_widget_set_margin_bottom(dBscale, 20);

	g_signal_connect(dBscale, "value-changed", G_CALLBACK(on_slider_changed), user_data);

	gtk_window_set_child(GTK_WINDOW(window), dBscale);
	gtk_window_present(GTK_WINDOW(window));
}
