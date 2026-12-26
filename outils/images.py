#!/usr/bin/env python3
"""Icône (48 × 48) et bannière (256 × 128) dessinées de zéro. Aucune image venue d'ailleurs."""
from PIL import Image, ImageDraw, ImageFont, ImageFilter
import os
os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); K=8; INK=(30,42,74,255)
def sombre(c,k=.78): return tuple(int(v*k) for v in c[:3])+(255,)
def perso(d,x,y,s,c,acc,chap):
    o=.055*s
    def rond(cx,cy,rx,ry,f): d.ellipse([x+(cx-rx)*s,y+(cy-ry)*s,x+(cx+rx)*s,y+(cy+ry)*s],fill=f)
    e=.05
    d.rounded_rectangle([x-(.36+e)*s,y-(.95+e)*s,x+(.36+e)*s,y+e*s],radius=.4*s,fill=INK); rond(0,-1.2,.44+e,.44+e,INK)
    d.rounded_rectangle([x-.36*s,y-.95*s,x+.36*s,y],radius=.36*s,fill=c); rond(0,-1.2,.44,.44,c); rond(0,-.38,.22,.26,tuple((v+255)//2 for v in c[:3])+(255,))
    if chap=='casquette': d.pieslice([x-.52*s,y-1.78*s,x+.52*s,y-.80*s],180,360,fill=INK); d.pieslice([x-.46*s,y-1.72*s,x+.46*s,y-.86*s],180,360,fill=acc); d.rounded_rectangle([x-.05*s,y-1.36*s,x+.68*s,y-1.22*s],radius=.06*s,fill=INK); d.rounded_rectangle([x-.0*s,y-1.34*s,x+.64*s,y-1.26*s],radius=.04*s,fill=acc)
    if chap=='couronne':
        p=lambda e:[(x+a*s,y+b*s) for a,b in ((-.34-e,-1.50+e),(-.40-e,-1.95-e*2),(-.17,-1.72-e),(0,-2.02-e*2),(.17,-1.72-e),(.40+e,-1.95-e*2),(.34+e,-1.50+e))]; d.polygon(p(.05),fill=INK); d.polygon(p(0),fill=acc)
    if chap=='pointu': d.polygon([(x-.44*s,y-1.44*s),(x+.44*s,y-1.44*s),(x+.05*s,y-2.32*s)],fill=INK); d.polygon([(x-.36*s,y-1.49*s),(x+.36*s,y-1.49*s),(x+.05*s,y-2.18*s)],fill=acc); rond(.05,-2.2,.13,.13,INK); rond(.05,-2.2,.09,.09,(255,255,255,255))
    for k in(-1,1): rond(k*.16,-1.2,.10,.13,(255,255,255,255)); rond(k*.16+.02,-1.18,.055,.065,INK); rond(k*.28,-1.05,.07,.045,(255,155,176,255))
    d.arc([x-.12*s,y-1.16*s,x+.12*s,y-.94*s],20,160,fill=INK,width=max(1,int(.045*s)))
def ciel(w,h):
    im=Image.new('RGBA',(w,h)); d=ImageDraw.Draw(im)
    for y in range(h): t=y/h; d.line([(0,y),(w,y)],fill=(int(94+(205-94)*t),int(184+(235-184)*t),int(242+(255-242)*t),255))
    return im
R,B,J,V=(240,72,62,255),(47,123,239,255),(255,200,61,255),(45,184,102,255)
im=ciel(48*K,48*K); d=ImageDraw.Draw(im); d.ellipse([-14*K,35*K,62*K,80*K],fill=(126,217,87,255)); perso(d,24*K,43*K,18.5*K,R,J,'couronne'); im.resize((48,48),Image.LANCZOS).convert('RGB').save('gfx/icone.png')
im=Image.new('RGBA',(256*K,128*K)); d=ImageDraw.Draw(im)
d.ellipse([20*K,100*K,236*K,132*K],fill=INK); d.ellipse([23*K,102*K,233*K,130*K],fill=(126,217,87,255))
perso(d,62*K,121*K,25*K,B,J,'casquette'); perso(d,194*K,121*K,25*K,V,(146,87,232,255),'pointu'); perso(d,128*K,124*K,26*K,R,J,'couronne')
f=ImageFont.truetype('gfx/fredoka-gras.ttf',52*K); d.text((128*K,31*K),'RzParty',font=f,anchor='mm',fill=INK,stroke_width=5*K,stroke_fill=INK); d.text((128*K,29*K),'RzParty',font=f,anchor='mm',fill=J)
im.resize((256,128),Image.LANCZOS).save('cia/banniere.png')
