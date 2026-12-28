#include "givimage.h"
#include <glib/gstdio.h>
#include <string.h>

static gchar *dir;
static gchar *path;

/* Exercise the fallback with no format plugins installed. */
static void check_row(gboolean alpha, const guint8 *row, guint width,
                      GivImageType expected)
{
    GError *error = NULL;
    guint channels = alpha ? 4 : 3;
    GdkPixbuf *source = gdk_pixbuf_new(GDK_COLORSPACE_RGB, alpha, 8, width, 1);
    memcpy(gdk_pixbuf_get_pixels(source), row, width * channels);
    g_assert_true(gdk_pixbuf_save(source, path, "png", &error, NULL));
    g_assert_no_error(error);
    g_object_unref(source);

    GivImage *image = giv_image_new_from_file(path, &error);
    g_assert_no_error(error);
    g_assert_nonnull(image);
    g_assert_cmpint(giv_image_get_type(image), ==, expected);

    GdkPixbuf *display = giv_image_get_pixbuf(image, 0, 0, 255);
    guint out_channels = gdk_pixbuf_get_n_channels(display);
    for (guint x = 0; x < width; x++) {
        const guint8 *out = gdk_pixbuf_get_pixels(display) + x * out_channels;
        const guint8 *in = row + x * channels;
        g_assert_cmpint(memcmp(out, in, 3), ==, 0);
        g_assert_cmpint(out_channels == 4 ? out[3] : 255, ==, alpha ? in[3] : 255);
    }

    g_object_unref(display);
    giv_image_unref(image);
}

static void color_at_right_edge(void)
{
    const guint8 row[] = {0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,255,255};
    check_row(TRUE, row, 4, GIVIMAGE_RGBA_U8);
}

static void translucent_gray(void)
{
    const guint8 row[] = {0,0,0,0, 64,64,64,127};
    check_row(TRUE, row, 2, GIVIMAGE_RGBA_U8);
}

static void opaque_gray(void)
{
    const guint8 row[] = {32,32,32,255, 120,120,120,255};
    check_row(TRUE, row, 2, GIVIMAGE_U8);
}

static void rgb(void)
{
    const guint8 row[] = {32,32,32, 200,10,15};
    check_row(FALSE, row, 2, GIVIMAGE_RGB_U8);
}

int main(int argc, char **argv)
{
    g_test_init(&argc, &argv, NULL);
    dir = g_dir_make_tmp("giv-pixbuf-XXXXXX", NULL);
    g_assert_nonnull(dir);
    path = g_build_filename(dir, "test.png", NULL);
    g_setenv("GIV_PLUGIN_DIR", dir, TRUE);
    g_test_add_func("/pixbuf/rgba/color-edge", color_at_right_edge);
    g_test_add_func("/pixbuf/rgba/translucent-gray", translucent_gray);
    g_test_add_func("/pixbuf/rgba/opaque-gray", opaque_gray);
    g_test_add_func("/pixbuf/rgb", rgb);
    int result = g_test_run();
    g_remove(path);
    g_rmdir(dir);
    g_free(path);
    g_free(dir);
    return result;
}
