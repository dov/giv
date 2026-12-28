pixbuf_load_test = executable(
  'test-pixbuf-load',
  'test-pixbuf-load.c',
  include_directories: include_directories('../src'),
  dependencies: dependency('gdk-pixbuf-2.0'),
  link_with: libgiv_image,
)
test('pixbuf-load', pixbuf_load_test)
