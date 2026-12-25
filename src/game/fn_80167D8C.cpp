#include "port/types.h"
#include "math/vec.h"
struct Character { char pad[0x34]; Vec3f pos; char pad40[0x60fc - 0x40]; S32 slot; char pad6100[0x294]; char anim[4]; };
struct Rider { GP(Character) c; };
struct Session { char pad[0xf4]; S32 character[4]; };   // character of each player slot
extern "C" {
extern char gEvents[];              // message hub
extern GP(Session) gGame;
void fn_80115880(Character*, float);     // change the player's health
int CAvatar_StartAnimation(Character*, U16, int, int, int, int);   // start a move
int sprintf(char*, const char*, ...);       // out a1=4   (sprintf)
char* strcat(char*, const char*);    // in a1=4 out a1=4   (strcat)
char* strcpy(char*, const char*);    // out a1=4   (strcpy)
int Sound__Play3DWithSourceAndVolumePitch(const char*, Vec3f*, float, float, int);    // sound at a position
int AvatarVoice__Say(char*, char*, int, float);      // play a named animation on the rider
void fn_801CA8D4(void*, int, int, void*);       // post a message
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
// Event on the float (raft; fl -> player at +0): optional damage (health change and message 0x200db with the amount
// in hundredths), an optional named event (sound at the player, the rider animation "<name>2" in its
// per-character form when the character has one, falling back to the plain one, and the effect of the same name),
// and an optional move for the player.
extern "C" void fn_80167D8C(Rider* fl, const char* name, int move, float damage)
{
    if ((int)(damage * 100.0f) > 0) {
        float loss = -damage;
        fn_80115880(fl->c, loss);
        fn_801CA8D4(gEvents, 0x200db, (int)(loss * 100.0f), fl->c);
    }
    if (name) {
        float rate = 1.0f;
        Sound__Play3DWithSourceAndVolumePitch(name, &fl->c->pos, rate, 0.0f, 0);
        int played = 0;
        PORT_TEMP0(char, plain[0x40]);
        PORT_TEMP0(char, own[0x40]);
        strcpy(plain, name);
        strcat(plain, "2");
        switch (gGame->character[fl->c->slot]) {
        case 4: sprintf(own, "jib_%s", plain); break;
        case 2: sprintf(own, "jbv_%s", plain); break;
        case 8: sprintf(own, "TLA_%s", plain); break;
        case 5: sprintf(own, "flo_%s", plain); break;
        case 6: sprintf(own, "fau_%s", plain); break;
        case 7: sprintf(own, "dju_%s", plain); break;
        case 3: sprintf(own, "loc_%s", plain); break;
        default: played = AvatarVoice__Say(fl->c->anim, plain, 0, rate); break;
        }
        if (!played) {
            if (!AvatarVoice__Say(fl->c->anim, own, 0, rate))
                AvatarVoice__Say(fl->c->anim, plain, 0, rate);
        }
    }
    if (name) ParticleEffect_Spawn(name, &fl->c->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    if (move != -1) CAvatar_StartAnimation(fl->c, move, 1, 0, 0, 1);
}
