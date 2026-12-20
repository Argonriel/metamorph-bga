// Native still plus a separate title pass for the cover. The film itself
// contains no text. Distances are in the 1600 x 900 design coordinate system.
extern "C" {
  Surface* cairo_image_surface_create_from_png(const char*);
  int cairo_surface_status(Surface*);
  int cairo_image_surface_get_width(Surface*);
  void cairo_mask_surface(Context*,Surface*,double,double);
}

static void wordmark(Surface *title){
  const double factor=566./cairo_image_surface_get_width(title);
  auto stamp=[&](C pigment,V offset){
    save();
    tr(V{942.,349.}+offset);
    sc(factor);
    color(pigment);
    cairo_mask_surface(g,title,0.,0.);
    pop();
  };
  // A hairline of the sky colour keeps the lettering clear of the leaves.
  for(int k=0;k<32;k++)
    stamp(bone,V{1.5,2.4}+unit(k*tau/32.)*6.1);
  stamp(bone,{0.,0.});
  stamp(cyan,{2.3,3.3});
  stamp(ink,{0.,0.});
}

int main(int argc,char **argv) {
  if(argc!=4)return 1;
  auto *title=cairo_image_surface_create_from_png(argv[1]);
  if(!title || cairo_surface_status(title))return 2;
  Frame canvas(3840);
  version=2;
  // 02:18.350, frame 16602 at 120 fps (zero-based).
  sequence(16602./120.,false);
  cairo_surface_flush(canvas.surf);
  if(cairo_surface_write_to_png(canvas.surf,argv[2]))return 3;
  wordmark(title);
  cairo_surface_destroy(title);
  cairo_surface_flush(canvas.surf);
  return cairo_surface_write_to_png(canvas.surf,argv[3])?4:0;
}
