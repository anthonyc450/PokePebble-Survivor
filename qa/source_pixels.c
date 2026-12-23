#define main watch_main
#include "../src/c/reefguard.c"
#undef main
// Read the palette-expanded pixels before entropy coding. This also checks
// transparent areas, aliased records and the reduced-size Aplite banks.
int main(void){
 int bank,count=0;
 GContext ctx={0};
 cx=100;cy=114;g.mode=RUN;
 while((bank=getchar())!=EOF){
  int lo=getchar(),hi=getchar(),size=lo+256*hi;
  assert(bank>=0 && bank<RESOURCE_COUNT && size>0 && size<2048);
  for(int i=0;i<size;i++){
   int w=getchar(),h=getchar();
   const PackedFrame *r=load_record(bank,i);
   assert(r && w==r->data[0] && h==r->data[1]);
   memset(framebuffer,0,sizeof framebuffer);
   draw_packed(&ctx,r,0,0,1,false);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++)
    assert(getchar()==framebuffer[cy-h/2+y][cx-w/2+x]);
   count++;
  }
 }
 assert(count==3692);
 printf("%d frames decoded pixel-for-pixel, including the compact banks.\n",count);
 return 0;
}
