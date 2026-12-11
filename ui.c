#include "ui.h"

static void on_dBgain_changed(GtkRange *range, gpointer user_data){
	hbEQ *eq = (hbEQ *)user_data;
	double dBgain = gtk_range_get_value(range);
	atomic_store(&eq->dBgain, dBgain);
}

static void on_f0_changed(GtkRange *range, gpointer user_data){
    hbEQ *eq = (hbEQ *)user_data;
    double f0 = gtk_range_get_value(range);
    atomic_store(&eq->f0, f0);
}

static void on_S_changed(GtkRange *range, gpointer user_data){
    hbEQ *eq = (hbEQ *)user_data;
    double S = gtk_range_get_value(range);
    atomic_store(&eq->S, S);
}

void activate(GtkApplication *app, gpointer user_data){
	GtkWidget *window = gtk_application_window_new(app);
	gtk_window_set_title(GTK_WINDOW(window), "HB_EQ");
	gtk_widget_set_size_request (window, 200, 400);
	gtk_window_set_default_size(GTK_WINDOW(window), 400, 400);

	GtkWidget *grid = gtk_grid_new();
	gtk_grid_set_row_spacing(GTK_GRID(grid), 12);
	gtk_grid_set_column_spacing(GTK_GRID(grid), 12);
	// 2. Center the grid horizontally and vertically inside the window
	gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);

	GtkWidget *dBscale = gtk_scale_new_with_range(GTK_ORIENTATION_VERTICAL, -6.0, 6.0, 0.2);
	gtk_range_set_value(GTK_RANGE(dBscale), 3.0);
	gtk_range_set_inverted(GTK_RANGE(dBscale), TRUE);
	gtk_scale_set_draw_value(GTK_SCALE(dBscale), TRUE);
	gtk_widget_set_margin_top(dBscale, 20);
	gtk_widget_set_margin_bottom(dBscale, 20);
	gtk_widget_set_vexpand(dBscale, TRUE);
	GtkWidget *dBlabel = gtk_label_new("dBgain");
	gtk_widget_set_margin_bottom(dBlabel, 20);

	GtkWidget *f0scale = gtk_scale_new_with_range(GTK_ORIENTATION_VERTICAL, 50.0, 2000.0, 20.0);
    gtk_range_set_value(GTK_RANGE(f0scale), 175.0);
    gtk_range_set_inverted(GTK_RANGE(f0scale), TRUE);
    gtk_scale_set_draw_value(GTK_SCALE(f0scale), TRUE);
    gtk_widget_set_margin_top(f0scale, 20);
    gtk_widget_set_margin_bottom(f0scale, 20);
	gtk_widget_set_vexpand(f0scale, TRUE);
	GtkWidget *f0label = gtk_label_new("f0");
	gtk_widget_set_margin_bottom(f0label, 20);

	GtkWidget *Sscale = gtk_scale_new_with_range(GTK_ORIENTATION_VERTICAL, 0.1, 1.0, 0.05);
    gtk_range_set_value(GTK_RANGE(Sscale), 1.0);
    gtk_range_set_inverted(GTK_RANGE(Sscale), TRUE);
    gtk_scale_set_draw_value(GTK_SCALE(Sscale), TRUE);
    gtk_widget_set_margin_top(Sscale, 20);
    gtk_widget_set_margin_bottom(Sscale, 20);
	gtk_widget_set_vexpand(Sscale, TRUE);
	GtkWidget *Slabel = gtk_label_new("S");
	gtk_widget_set_margin_bottom(Slabel, 20);

	g_signal_connect(dBscale, "value-changed", G_CALLBACK(on_dBgain_changed), user_data);
	g_signal_connect(f0scale, "value-changed", G_CALLBACK(on_f0_changed), user_data);
	g_signal_connect(Sscale, "value-changed", G_CALLBACK(on_S_changed), user_data);

	// Attach to grid: (grid, child, column, row, width, height)
	gtk_grid_attach(GTK_GRID(grid), dBscale, 0, 0, 1, 1);
	gtk_grid_attach(GTK_GRID(grid), dBlabel, 0, 1, 1, 1);
	gtk_grid_attach(GTK_GRID(grid), f0scale, 1, 0, 1, 1);
	gtk_grid_attach(GTK_GRID(grid), f0label, 1, 1, 1, 1);
	gtk_grid_attach(GTK_GRID(grid), Sscale, 2, 0, 1, 1);
	gtk_grid_attach(GTK_GRID(grid), Slabel, 2, 1, 1, 1);

	gtk_window_set_child(GTK_WINDOW(window), grid);
	gtk_window_present(GTK_WINDOW(window));
}
