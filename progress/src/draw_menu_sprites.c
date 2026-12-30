typedef struct 
{
  u8 pad0[6];
  s16 w;
  s16 h;
  u16 sw;
  u16 sh;
  u16 flags;
  void *data;
  void *pal;
} SprImg;
typedef struct SprNode
{
  u16 x;
  u16 y;
  u16 flags;
  u8 r;
  u8 g;
  u8 b;
  u8 a;
  u8 padA[2];
  SprImg *img;
  struct SprNode *next;
} SprNode;
extern f32 screenScaleX;
extern f32 screenScaleY;
void queue_sprite(s16, s16, s16, s16, s32, s32, void *, void *, s32, s32, s32, s32, s32, s32);
/**
 * Queue a menu screen's sprite list for drawing: walks the SprNode list, centres flag-bit-0 sprites
 * horizontally on the 320-wide screen, scales position and size by screenScaleX/Y, caps each node's
 * alpha by the fade amount, and queues it (with its palette only when the image flags say so). The
 * menuState argument is unused here; update_and_draw_menu passes it to every menu draw helper.
 */
void draw_menu_sprites(s32 menuState, SprNode *node, short fade)
{
  SprImg *img;
  s16 x;
  s16 y;
  u8 alpha;
  if (node != NULL)
  {
    do
    {
      img = node->img;
      if (img->data != NULL)
      {
        if (node->flags & 1)
        {
          x = ((u32) (0x140 - img->w)) >> 1;
        }
        else
        {
          x = node->x;
        }
        alpha = node->a;
        y = node->y;
        if (((s16) fade) != 0)
        {
          if (((s16) fade) < alpha)
          {
            alpha -= fade;
          }
          else
          {
            alpha = 0;
          }
        }
        queue_sprite((s16) (x * screenScaleX), (s16) (y * screenScaleY), (s16) (img->w * screenScaleX), (s16) (img->h * screenScaleY), img->w, img->h, img->data, (img->flags & 1) ? (img->pal) : (NULL), img->sw, img->sh, node->r, node->g, node->b, alpha);
      }
      node = node->next;
    }
    while (node != NULL);
  }
}


