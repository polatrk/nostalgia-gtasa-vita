from PIL import Image,ImageFont,ImageDraw
with open('src/glyphs.h','w') as f:
 for name,size,style in [('body',18,'Bold'),('title',30,'BlackItalic'),('small',14,'Bold')]:
  font=ImageFont.truetype('/usr/share/fonts/truetype/lato/Lato-'+style+'.ttf',size)
  print('static const unsigned char '+name+'[95][1+40*40]={',file=f)
  for c in range(32,127):
   im=Image.new('L',(40,40));ImageDraw.Draw(im).text((2,size),chr(c),font=font,anchor='ls',fill=255)
   print('{'+str(round(font.getlength(chr(c))))+','+','.join(map(str,im.tobytes().rstrip(b'\0')))+'},',file=f)
  print('};',file=f)
