// Still-only title layer for the 4K jacket. No text is drawn by film.cpp
// during a regular movie export. Compose on the native vector scene.
extern "C" {
  Surface* cairo_image_surface_create_from_png(const char*);
  int cairo_surface_status(Surface*);
  int cairo_image_surface_get_width(Surface*);
  void cairo_mask_surface(Context*,Surface*,double,double);
}
int main(int argc,char **argv) {
  if(argc!=4)return 1;
  auto *title=cairo_image_surface_create_from_png(argv[1]);
  if(!title || cairo_surface_status(title))return 2;
  Frame canvas(3840);
  version=2;
  // Scene time is exactly frame 12318 on the 120 Hz timeline (zero-based).
  sequence(12318./120.,false);
  cairo_surface_flush(canvas.surf);
  if(cairo_surface_write_to_png(canvas.surf,argv[2]))return 3;
  save();
  tr({80.,50.});
  sc(774./cairo_image_surface_get_width(title));
  color(bone);
  cairo_mask_surface(g,title,0.,0.);
  pop();
  cairo_surface_destroy(title);
  cairo_surface_flush(canvas.surf);
  return cairo_surface_write_to_png(canvas.surf,argv[3])?4:0;
}
