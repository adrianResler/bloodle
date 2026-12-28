#include <stdint.h>
#include <stddef.h>

// Draw plain UTF-8 into an 8-bit coverage mask. Leave it untouched if the
// paragraph doesn't fit, so the caller can retry at a smaller point size.
#ifdef __APPLE__
#include <CoreText/CoreText.h>
#else
#include <pango/pangocairo.h>
#endif

int32_t bloodle_typeset(uint8_t *mask, size_t capacity, int32_t width,
                        const uint8_t *text, size_t length, int32_t size, int32_t serif) {
    if (width <= 0 || capacity < (size_t)width || !length) return 0;
    int height = capacity / width;
#ifdef __APPLE__
    CFStringRef string = CFStringCreateWithBytes(NULL, text, length, kCFStringEncodingUTF8, false);
    if (!string) return 0;
    CTFontRef font = CTFontCreateWithName(serif ? CFSTR("Georgia-Bold") : CFSTR("HelveticaNeue-Medium"), size, NULL);
    CTTextAlignment center = kCTTextAlignmentCenter;
    CTParagraphStyleSetting setting = { kCTParagraphStyleSpecifierAlignment, sizeof(center), &center };
    CTParagraphStyleRef style = CTParagraphStyleCreate(&setting, 1);
    const void *keys[] = { kCTFontAttributeName, kCTParagraphStyleAttributeName, kCTForegroundColorFromContextAttributeName };
    const void *values[] = { font, style, kCFBooleanTrue };
    CFDictionaryRef attrs = CFDictionaryCreate(NULL, keys, values, 3, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    CFAttributedStringRef line = CFAttributedStringCreate(NULL, string, attrs);
    CTFramesetterRef setter = CTFramesetterCreateWithAttributedString(line);
    CFRange all = CFRangeMake(0, 0);
    CGSize bounds = CTFramesetterSuggestFrameSizeWithConstraints(setter, all, NULL, CGSizeMake(width, CGFLOAT_MAX), NULL);
    int fits = 0;
    if (bounds.height <= height && bounds.width <= width) {
        CGPathRef path = CGPathCreateWithRect(CGRectMake(0, 0, width, height), NULL);
        CTFrameRef frame = CTFramesetterCreateFrame(setter, all, path, NULL);
        if (CTFrameGetVisibleStringRange(frame).length == CFStringGetLength(string)) {
            CGColorSpaceRef gray = CGColorSpaceCreateDeviceGray();
            CGContextRef ctx = CGBitmapContextCreate(mask, width, height, 8, width, gray, kCGImageAlphaNone);
            if (ctx) {
                CGContextSetGrayFillColor(ctx, 1, 1);
                CGContextTranslateCTM(ctx, 0, -(height - bounds.height) / 2);
                CTFrameDraw(frame, ctx);
                CGContextRelease(ctx);
                fits = 1;
            }
            CGColorSpaceRelease(gray);
        }
        CFRelease(frame);
        CGPathRelease(path);
    }
    CFRelease(setter); CFRelease(line); CFRelease(attrs);
    CFRelease(style); CFRelease(font); CFRelease(string);
#else
    cairo_surface_t *surface = cairo_image_surface_create_for_data(mask, CAIRO_FORMAT_A8, width, height, width);
    cairo_t *ctx = cairo_create(surface);
    PangoLayout *layout = pango_cairo_create_layout(ctx);
    PangoFontDescription *font = pango_font_description_from_string(serif ? "DejaVu Serif Bold" : "DejaVu Sans");
    pango_font_description_set_absolute_size(font, size * PANGO_SCALE);
    pango_layout_set_font_description(layout, font);
    pango_layout_set_width(layout, width * PANGO_SCALE);
    pango_layout_set_wrap(layout, PANGO_WRAP_WORD_CHAR);
    pango_layout_set_alignment(layout, PANGO_ALIGN_CENTER);
    pango_layout_set_text(layout, (const char *)text, length);
    int w, h;
    pango_layout_get_pixel_size(layout, &w, &h);
    int fits = w <= width && h <= height;
    if (fits) {
        cairo_move_to(ctx, 0, (height - h) / 2);
        pango_cairo_show_layout(ctx, layout);
        fits = cairo_status(ctx) == CAIRO_STATUS_SUCCESS;
    }
    pango_font_description_free(font);
    g_object_unref(layout);
    cairo_destroy(ctx);
    cairo_surface_destroy(surface);
#endif
    return fits;
}
