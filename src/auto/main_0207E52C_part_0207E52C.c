/* Split from main_0207E52C.c; original range 0x0207E52C–0x0207EF5C. */
#include "common.h"
#include "battle_map.h"
typedef struct { s32 values[4]; } TerrainVariants7E52;
typedef struct { s16 x,y,z; } TerrainOffset7E52;
typedef struct { TerrainOffset7E52 values[4]; } TerrainNeighbors7E52;

#pragma opt_lifetimes off
#pragma opt_instruction_scheduling off
s32 func_0207e52c(s32 x,s32 y) {
s32 GetTerrainDualVariant(s32,s32);s32 GetTerrainConnectionVariant(s32,s32);s32 GetTerrainEdgeVariant(s32,s32);s32 GetTerrainVariant1(s32,s32);s32 GetTerrainVariant7(s32,s32);s32 GetTerrainVariant53(s32,s32);s32 GetTerrainVariant220(s32,s32);s32 GetTerrainVariant224(s32,s32);
extern TerrainVariants7E52 data_020ebe04,data_020ebe14,data_020ebe24;
extern TerrainNeighbors7E52 gTerrainNeighborOffsets;
extern void **gCurrentMap;
extern void *gTerrainTileset;
extern M2C_UNK gTerrainClassFlags;
u16 *lookup;
TerrainVariants7E52 variantsA,variantsB,variantsC;
TerrainNeighbors7E52 adjacent0,adjacent1,adjacent2,adjacent3,adjacent4,adjacent5;
s32 i,nx,ny,index,type,row;
u16 tile;
u32 bits=0;
u8 *map;
variantsA=data_020ebe04;variantsB=data_020ebe14;variantsC=data_020ebe24;
map=*gCurrentMap;
lookup=M2C_FIELD(&gTerrainTileset,u16 **,4);
row=M2C_FIELD(map+y*2,u16 *,0x3758);
index=row+x;
tile=lookup[M2C_FIELD(map+index*2,u16 *,0xa10)];
switch(tile){
case 1:return GetTerrainVariant1(x,y);
case 7:return GetTerrainVariant7(x,y);
case 53:return GetTerrainVariant53(x,y);
case 220:return GetTerrainVariant220(x,y);
case 224:return GetTerrainVariant224(x,y);
case 56:
adjacent0=gTerrainNeighborOffsets;
for(i=0;i<4;i++){
nx=x+adjacent0.values[i].x;ny=y+adjacent0.values[i].y;
if(nx<0||ny<0)continue;
map=*gCurrentMap;
if(nx>=M2C_FIELD(map,u16 *,0x5144)||ny>=M2C_FIELD(map,u16 *,0x5146))continue;
index=M2C_FIELD(map+ny*2,u16 *,0x3758)+nx;
type=lookup[M2C_FIELD(map+index*2,u16 *,0xa10)];
if(M2C_FIELD(&gTerrainClassFlags,u32 *,type*8)&3145728)bits=(u8)(bits|(1<<i));
}
switch(bits){
case 1:
if(x>=0&&(ny=y+(1))>=0&&x<M2C_FIELD(*gCurrentMap,u16 *,0x5144)&&ny<M2C_FIELD(*gCurrentMap,u16 *,0x5146))break;
bits=(u8)(bits|8);break;
case 2:
if((nx=x+(1))>=0&&y>=0&&nx<M2C_FIELD(*gCurrentMap,u16 *,0x5144)&&y<M2C_FIELD(*gCurrentMap,u16 *,0x5146))break;
bits=(u8)(bits|4);break;
case 4:
if((nx=x+(-1))>=0&&y>=0&&nx<M2C_FIELD(*gCurrentMap,u16 *,0x5144)&&y<M2C_FIELD(*gCurrentMap,u16 *,0x5146))break;
bits=(u8)(bits|2);break;
case 8:
if(x>=0&&(ny=y+(-1))>=0&&x<M2C_FIELD(*gCurrentMap,u16 *,0x5144)&&ny<M2C_FIELD(*gCurrentMap,u16 *,0x5146))break;
bits=(u8)(bits|1);break;
}
return (u16)(tile+bits);
case 104:
adjacent1=gTerrainNeighborOffsets;
for(i=0;i<4;i++){
nx=x+adjacent1.values[i].x;ny=y+adjacent1.values[i].y;
if(nx<0||ny<0)continue;
map=*gCurrentMap;
if(nx>=M2C_FIELD(map,u16 *,0x5144)||ny>=M2C_FIELD(map,u16 *,0x5146))continue;
index=M2C_FIELD(map+ny*2,u16 *,0x3758)+nx;
type=lookup[M2C_FIELD(map+index*2,u16 *,0xa10)];
if(M2C_FIELD(&gTerrainClassFlags,u32 *,type*8)&3211264)bits=(u8)(bits|(1<<i));
}
return (u16)(tile+bits);
case 120:
adjacent2=gTerrainNeighborOffsets;
for(i=0;i<4;i++){
nx=x+adjacent2.values[i].x;ny=y+adjacent2.values[i].y;
if(nx<0||ny<0)continue;
map=*gCurrentMap;
if(nx>=M2C_FIELD(map,u16 *,0x5144)||ny>=M2C_FIELD(map,u16 *,0x5146))continue;
index=M2C_FIELD(map+ny*2,u16 *,0x3758)+nx;
type=lookup[M2C_FIELD(map+index*2,u16 *,0xa10)];
if(M2C_FIELD(&gTerrainClassFlags,u32 *,type*8)&3211264)bits=(u8)(bits|(1<<i));
}
return (u16)(tile+bits);
case 88:
case 152:
{u8 specialBits=0;
adjacent3=gTerrainNeighborOffsets;
for(i=0;i<4;i++){
nx=x+adjacent3.values[i].x;ny=y+adjacent3.values[i].y;
if(nx<0||ny<0)continue;
map=*gCurrentMap;
if(nx>=M2C_FIELD(map,u16 *,0x5144)||ny>=M2C_FIELD(map,u16 *,0x5146))continue;
index=M2C_FIELD(map+ny*2,u16 *,0x3758)+nx;
type=lookup[M2C_FIELD(map+index*2,u16 *,0xa10)];
if(M2C_FIELD(&gTerrainClassFlags,u32 *,type*8)&8388608)specialBits=(u8)(specialBits|(1<<i));
}
return (u16)(tile+specialBits);
}
case 72:
case 136:
{u8 specialBits=0;
adjacent4=gTerrainNeighborOffsets;
for(i=0;i<4;i++){
nx=x+adjacent4.values[i].x;ny=y+adjacent4.values[i].y;
if(nx<0||ny<0)continue;
map=*gCurrentMap;
if(nx>=M2C_FIELD(map,u16 *,0x5144)||ny>=M2C_FIELD(map,u16 *,0x5146))continue;
index=M2C_FIELD(map+ny*2,u16 *,0x3758)+nx;
type=lookup[M2C_FIELD(map+index*2,u16 *,0xa10)];
if(M2C_FIELD(&gTerrainClassFlags,u32 *,type*8)&12582912)specialBits=(u8)(specialBits|(1<<i));
}
switch(specialBits){
case 1:
if(x>=0&&(ny=y+(1))>=0&&x<M2C_FIELD(*gCurrentMap,u16 *,0x5144)&&ny<M2C_FIELD(*gCurrentMap,u16 *,0x5146))break;
specialBits=(u8)(specialBits|8);break;
case 2:
if((nx=x+(1))>=0&&y>=0&&nx<M2C_FIELD(*gCurrentMap,u16 *,0x5144)&&y<M2C_FIELD(*gCurrentMap,u16 *,0x5146))break;
specialBits=(u8)(specialBits|4);break;
case 4:
if((nx=x+(-1))>=0&&y>=0&&nx<M2C_FIELD(*gCurrentMap,u16 *,0x5144)&&y<M2C_FIELD(*gCurrentMap,u16 *,0x5146))break;
specialBits=(u8)(specialBits|2);break;
case 8:
if(x>=0&&(ny=y+(-1))>=0&&x<M2C_FIELD(*gCurrentMap,u16 *,0x5144)&&ny<M2C_FIELD(*gCurrentMap,u16 *,0x5146))break;
specialBits=(u8)(specialBits|1);break;
}
return (u16)(tile+specialBits);
}
case 14:
adjacent5=gTerrainNeighborOffsets;
for(i=0;i<4;i++){
nx=x+adjacent5.values[i].x;ny=y+adjacent5.values[i].y;
if(nx<0||ny<0)continue;
map=*gCurrentMap;
if(nx>=M2C_FIELD(map,u16 *,0x5144)||ny>=M2C_FIELD(map,u16 *,0x5146))continue;
index=M2C_FIELD(map+ny*2,u16 *,0x3758)+nx;
type=lookup[M2C_FIELD(map+index*2,u16 *,0xa10)];
if(M2C_FIELD(&gTerrainClassFlags,u32 *,type*8)&0x1000000)bits=(u8)(bits|(1<<i));
}
return (u16)(tile+bits);

case 227:return GetTerrainDualVariant(x,y);
case 173:return GetTerrainConnectionVariant(x,y);
case 265:return GetTerrainEdgeVariant(x,y);
case 44:case 48:case 168:
nx=x+1;
if(nx>=0&&y>=0){
map=*gCurrentMap;
if(nx<M2C_FIELD(map,u16 *,0x5144)&&y<M2C_FIELD(map,u16 *,0x5146)){
index=row+nx;
if(tile==lookup[M2C_FIELD(map+index*2,u16 *,0xa10)])bits++;
}}
nx=x-1;
if(nx>=0&&y>=0){
map=*gCurrentMap;
if(nx<M2C_FIELD(map,u16 *,0x5144)&&y<M2C_FIELD(map,u16 *,0x5146)){
index=row+nx;
if(tile==lookup[M2C_FIELD(map+index*2,u16 *,0xa10)])bits+=2;
}}
if(tile==44)tile=variantsA.values[bits];
if(tile==48)tile=variantsB.values[bits];
if(tile==168)tile=variantsC.values[bits];
return tile;
default:return tile;
}
}
#pragma opt_instruction_scheduling reset
#pragma opt_lifetimes reset
/* Returns the autotile variant a map cell's terrain class draws with: class 0x34
 * always reports variant 5, otherwise the class's flags pick the single-tile,
 * connected or edge variant family (0 when the class uses none of them). */
s32 GetTerrainClassVariant(s32 x, s32 y, s32 terrainClass);

/* Maps a tileset tile id to the packed terrain value kept per map cell: the
 * terrain type is in the low five bits, variant/owner bits above it. */
s32 GetTerrainValueForTile(s32 tileId);

