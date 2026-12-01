#include "common.h"
#pragma thumb off

/* Dispatch the channel callback only when its registered tag matches. */
void Sound_DispatchChannelCallback(s32 message) {
    typedef struct {
        void (*callback)(int);
        int user;
        u8 tag;
        u8 pad[3];
    } ChannelCallback;
    extern ChannelCallback gSoundChannelCallbacks[];
    ChannelCallback *channel = &gSoundChannelCallbacks[message & 255];

    if ((u8)(message >> 8) != channel->tag) return;
    if (channel->callback) channel->callback(channel->user);
}
