/** 
 @file  packet.c
 @brief ENet packet management functions
*/
#include <string.h>
#include <stdint.h>
#define ENET_BUILDING_LIB 1
#include "enet.h"
#include "g_protocol.h"

/** @defgroup Packet ENet packet functions 
    @{ 
*/

/** Creates a packet that may be sent to a peer.
    @param data         initial contents of the packet's data; the packet's data will remain uninitialized if data is NULL.
    @param dataLength   size of the data allocated for this packet
    @param flags        flags for this packet as described for the ENetPacket structure.
    @returns the packet on success, NULL on failure
*/
ENetPacket *
enet_packet_create (const void * data, size_t dataLength, enet_uint32 flags)
{
    ENetPacket * packet = (ENetPacket *) enet_malloc (sizeof (ENetPacket));
    if (packet == NULL)
      return NULL;

    if (flags & ENET_PACKET_FLAG_NO_ALLOCATE)
      packet -> data = (enet_uint8 *) data;
    else
    if (dataLength <= 0)
      packet -> data = NULL;
    else
    {
       packet -> data = (enet_uint8 *) enet_malloc (dataLength);
       if (packet -> data == NULL)
       {
          enet_free (packet);
          return NULL;
       }

       if (data != NULL)
         memcpy (packet -> data, data, dataLength);
    }

    packet -> referenceCount = 0;
    packet -> flags = flags;
    packet -> dataLength = dataLength;
    packet -> freeCallback = NULL;
    packet -> userData = NULL;

    return packet;
}

/** Destroys the packet and deallocates its data.
    @param packet packet to be destroyed
*/
void
enet_packet_destroy (ENetPacket * packet)
{
    if (packet == NULL)
      return;

    if (packet -> freeCallback != NULL)
      (* packet -> freeCallback) (packet);
    if (! (packet -> flags & ENET_PACKET_FLAG_NO_ALLOCATE) &&
        packet -> data != NULL)
      enet_free (packet -> data);
    enet_free (packet);
}

/** Attempts to resize the data in the packet to length specified in the 
    dataLength parameter 
    @param packet packet to resize
    @param dataLength new size for the packet data
    @returns 0 on success, < 0 on failure
*/
int
enet_packet_resize (ENetPacket * packet, size_t dataLength)
{
    enet_uint8 * newData;
   
    if (dataLength <= packet -> dataLength || (packet -> flags & ENET_PACKET_FLAG_NO_ALLOCATE))
    {
       packet -> dataLength = dataLength;

       return 0;
    }

    newData = (enet_uint8 *) enet_malloc (dataLength);
    if (newData == NULL)
      return -1;

    if (packet -> data != NULL)
    {
       if (packet -> dataLength > 0)
         memcpy (newData, packet -> data, packet -> dataLength);

       enet_free (packet -> data);
    }

    packet -> data = newData;
    packet -> dataLength = dataLength;

    return 0;
}

static const enet_uint32 crcTable [256] =
{
    0,          0x77073096, 0xEE0E612C, 0x990951BA, 0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3,
    0x0EDB8832, 0x79DCB8A4, 0xE0D5E91E, 0x97D2D988, 0x09B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91,
    0x1DB71064, 0x6AB020F2, 0xF3B97148, 0x84BE41DE, 0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7,
    0x136C9856, 0x646BA8C0, 0xFD62F97A, 0x8A65C9EC, 0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5,
    0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172, 0x3C03E4D1, 0x4B04D447, 0xD20D85FD, 0xA50AB56B,
    0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940, 0x32D86CE3, 0x45DF5C75, 0xDCD60DCF, 0xABD13D59,
    0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423, 0xCFBA9599, 0xB8BDA50F,
    0x2802B89E, 0x5F058808, 0xC60CD9B2, 0xB10BE924, 0x2F6F7C87, 0x58684C11, 0xC1611DAB, 0xB6662D3D,
    0x76DC4190, 0x01DB7106, 0x98D220BC, 0xEFD5102A, 0x71B18589, 0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433,
    0x7807C9A2, 0x0F00F934, 0x9609A88E, 0xE10E9818, 0x7F6A0DBB, 0x086D3D2D, 0x91646C97, 0xE6635C01,
    0x6B6B51F4, 0x1C6C6162, 0x856530D8, 0xF262004E, 0x6C0695ED, 0x1B01A57B, 0x8208F4C1, 0xF50FC457,
    0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA, 0xFCB9887C, 0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65,
    0x4DB26158, 0x3AB551CE, 0xA3BC0074, 0xD4BB30E2, 0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB,
    0x4369E96A, 0x346ED9FC, 0xAD678846, 0xDA60B8D0, 0x44042D73, 0x33031DE5, 0xAA0A4C5F, 0xDD0D7CC9,
    0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086, 0x5768B525, 0x206F85B3, 0xB966D409, 0xCE61E49F,
    0x5EDEF90E, 0x29D9C998, 0xB0D09822, 0xC7D7A8B4, 0x59B33D17, 0x2EB40D81, 0xB7BD5C3B, 0xC0BA6CAD,
    0xEDB88320, 0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A, 0xEAD54739, 0x9DD277AF, 0x04DB2615, 0x73DC1683,
    0xE3630B12, 0x94643B84, 0x0D6D6A3E, 0x7A6A5AA8, 0xE40ECF0B, 0x9309FF9D, 0x0A00AE27, 0x7D079EB1,
    0xF00F9344, 0x8708A3D2, 0x1E01F268, 0x6906C2FE, 0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7,
    0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC, 0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43, 0x60B08ED5,
    0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4, 0x4FDFF252, 0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B,
    0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6, 0x41047A60, 0xDF60EFC3, 0xA867DF55, 0x316E8EEF, 0x4669BE79,
    0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236, 0xCC0C7795, 0xBB0B4703, 0x220216B9, 0x5505262F,
    0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92, 0x5CB36A04, 0xC2D7FFA7, 0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D,
    0x9B64C2B0, 0xEC63F226, 0x756AA39C, 0x026D930A, 0x9C0906A9, 0xEB0E363F, 0x72076785, 0x5005713,
    0x95BF4A82, 0xE2B87A14, 0x7BB12BAE, 0x0CB61B38, 0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7, 0xBDBDF21,
    0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E, 0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777,
    0x88085AE6, 0xFF0F6A70, 0x66063BCA, 0x11010B5C, 0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45,
    0xA00AE278, 0xD70DD2EE, 0x4E048354, 0x3903B3C2, 0xA7672661, 0xD06016F7, 0x4969474D, 0x3E6E77DB,
    0xAED16A4A, 0xD9D65ADC, 0x40DF0B66, 0x37D83BF0, 0xA9BCAE53, 0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9,
    0xBDBDF21C, 0xCABAC28A, 0x53B39330, 0x24B4A3A6, 0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF,
    0xB3667A2E, 0xC4614AB8, 0x5D681B02, 0x2A6F2B94, 0xB40BBE37, 0xC30C8EA1, 0x5A05DF1B, 0x2D02EF8D
};

enet_uint32
enet_crc32 (const ENetBuffer * buffers, size_t bufferCount)
{
    enet_uint32 crc = 0xFFFFFFFF;

    while (bufferCount -- > 0)
    {
        const enet_uint8 * data = (const enet_uint8 *) buffers -> data,
                         * dataEnd = & data [buffers -> dataLength];

        while (data < dataEnd)
        {
            crc = (crc >> 8) ^ crcTable [(crc & 0xFF) ^ *data++];
        }

        ++ buffers;
    }

    return ENET_HOST_TO_NET_32 (~ crc);
}

// Helper functions for endianness
static void write_int32_le(unsigned char* buf, int32_t val) {
    buf[0] = val & 0xFF;
    buf[1] = (val >> 8) & 0xFF;
    buf[2] = (val >> 16) & 0xFF;
    buf[3] = (val >> 24) & 0xFF;
}
static int32_t read_int32_le(const unsigned char* buf) {
    return (int32_t)buf[0] | ((int32_t)buf[1] << 8) | ((int32_t)buf[2] << 16) | ((int32_t)buf[3] << 24);
}
static void write_float_le(unsigned char* buf, float val) {
    uint32_t ival;
    memcpy(&ival, &val, sizeof(float));
    write_int32_le(buf, ival);
}
static float read_float_le(const unsigned char* buf) {
    uint32_t ival = (uint32_t)read_int32_le(buf);
    float fval;
    memcpy(&fval, &ival, sizeof(float));
    return fval;
}

size_t pack_playercommand(const PlayerCommand* cmd, unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 20) return 0;
    write_int32_le(buffer+0, cmd->player_id);
    write_int32_le(buffer+4, cmd->cmd_type);
    write_float_le(buffer+8, cmd->dx);
    write_float_le(buffer+12, cmd->dy);
    write_int32_le(buffer+16, cmd->tick);
    return 20;
}

size_t unpack_playercommand(PlayerCommand* cmd, const unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 20) return 0;
    cmd->player_id = read_int32_le(buffer+0);
    cmd->cmd_type = read_int32_le(buffer+4);
    cmd->dx = read_float_le(buffer+8);
    cmd->dy = read_float_le(buffer+12);
    cmd->tick = read_int32_le(buffer+16);
    return 20;
}

size_t pack_gamestate(const GameStatePacket* state, unsigned char* buffer, size_t buffer_size) {
    size_t offset = 0;
    if (buffer_size < 4) return 0;
    write_int32_le(buffer+offset, state->tick); offset += 4;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        write_int32_le(buffer+offset, state->players[i].id); offset += 4;
        write_float_le(buffer+offset, state->players[i].x); offset += 4;
        write_float_le(buffer+offset, state->players[i].y); offset += 4;
        write_int32_le(buffer+offset, state->players[i].hp); offset += 4;
        write_int32_le(buffer+offset, state->players[i].team); offset += 4;
        write_int32_le(buffer+offset, state->players[i].lane); offset += 4;
        write_int32_le(buffer+offset, state->players[i].alive); offset += 4;
        write_int32_le(buffer+offset, state->players[i].gold); offset += 4;
        write_int32_le(buffer+offset, state->players[i].damage); offset += 4;
        write_int32_le(buffer+offset, state->players[i].hero_id); offset += 4;
        write_int32_le(buffer+offset, state->players[i].level); offset += 4;
        write_int32_le(buffer+offset, state->players[i].experience); offset += 4;
        for (int j = 0; j < MAX_ITEMS; ++j) {
            write_int32_le(buffer+offset, state->players[i].items[j].id); offset += 4;
            write_int32_le(buffer+offset, state->players[i].items[j].type); offset += 4;
            write_int32_le(buffer+offset, state->players[i].items[j].value); offset += 4;
        }
        write_int32_le(buffer+offset, state->players[i].is_spectator); offset += 4;
        for (int a = 0; a < NUM_ABILITIES; ++a) {
            write_int32_le(buffer+offset, state->players[i].abilities[a].type); offset += 4;
            write_int32_le(buffer+offset, state->players[i].abilities[a].cooldown); offset += 4;
            write_int32_le(buffer+offset, state->players[i].abilities[a].last_used); offset += 4;
            write_int32_le(buffer+offset, state->players[i].abilities[a].value); offset += 4;
        }
    }
    for (int i = 0; i < MAX_TURRETS; ++i) {
        write_int32_le(buffer+offset, state->turrets[i].id); offset += 4;
        write_float_le(buffer+offset, state->turrets[i].x); offset += 4;
        write_float_le(buffer+offset, state->turrets[i].y); offset += 4;
        write_int32_le(buffer+offset, state->turrets[i].hp); offset += 4;
        write_int32_le(buffer+offset, state->turrets[i].team); offset += 4;
        write_int32_le(buffer+offset, state->turrets[i].lane); offset += 4;
        write_int32_le(buffer+offset, state->turrets[i].alive); offset += 4;
    }
    for (int i = 0; i < MAX_MINIONS; ++i) {
        write_int32_le(buffer+offset, state->minions[i].id); offset += 4;
        write_float_le(buffer+offset, state->minions[i].x); offset += 4;
        write_float_le(buffer+offset, state->minions[i].y); offset += 4;
        write_int32_le(buffer+offset, state->minions[i].hp); offset += 4;
        write_int32_le(buffer+offset, state->minions[i].team); offset += 4;
        write_int32_le(buffer+offset, state->minions[i].lane); offset += 4;
        write_int32_le(buffer+offset, state->minions[i].alive); offset += 4;
    }
    for (int i = 0; i < 2; ++i) {
        write_int32_le(buffer+offset, state->team_scores[i]); offset += 4;
    }
    write_int32_le(buffer+offset, state->win_state); offset += 4;
    for (int i = 0; i < MAX_OBSTACLES; ++i) {
        write_int32_le(buffer+offset, state->obstacles[i].id); offset += 4;
        write_float_le(buffer+offset, state->obstacles[i].x); offset += 4;
        write_float_le(buffer+offset, state->obstacles[i].y); offset += 4;
        write_float_le(buffer+offset, state->obstacles[i].w); offset += 4;
        write_float_le(buffer+offset, state->obstacles[i].h); offset += 4;
    }
    for (int i = 0; i < MAX_LEADERBOARD; ++i) {
        write_int32_le(buffer+offset, state->leaderboard[i].player_id); offset += 4;
        write_int32_le(buffer+offset, state->leaderboard[i].kills); offset += 4;
        write_int32_le(buffer+offset, state->leaderboard[i].deaths); offset += 4;
        write_int32_le(buffer+offset, state->leaderboard[i].assists); offset += 4;
        write_int32_le(buffer+offset, state->leaderboard[i].damage); offset += 4;
    }
    for (int i = 0; i < MAX_NEUTRALS; ++i) {
        write_int32_le(buffer+offset, state->neutrals[i].id); offset += 4;
        write_float_le(buffer+offset, state->neutrals[i].x); offset += 4;
        write_float_le(buffer+offset, state->neutrals[i].y); offset += 4;
        write_int32_le(buffer+offset, state->neutrals[i].hp); offset += 4;
        write_int32_le(buffer+offset, state->neutrals[i].alive); offset += 4;
    }
    for (int i = 0; i < MAX_BUFFS; ++i) {
        write_int32_le(buffer+offset, state->buffs[i].player_id); offset += 4;
        write_int32_le(buffer+offset, state->buffs[i].type); offset += 4;
        write_int32_le(buffer+offset, state->buffs[i].duration); offset += 4;
    }
    for (int t = 0; t < 2; ++t) {
        for (int y = 0; y < MAP_HEIGHT; ++y) {
            for (int x = 0; x < MAP_WIDTH; ++x) {
                buffer[offset++] = state->vision[t][y][x];
            }
        }
    }
    write_int32_le(buffer+offset, state->lobby_state); offset += 4;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        write_int32_le(buffer+offset, state->team_selection[i]); offset += 4;
    }
    return offset;
}

size_t unpack_gamestate(GameStatePacket* state, const unsigned char* buffer, size_t buffer_size) {
    size_t offset = 0;
    if (buffer_size < 4) return 0;
    state->tick = read_int32_le(buffer+offset); offset += 4;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        state->players[i].id = read_int32_le(buffer+offset); offset += 4;
        state->players[i].x = read_float_le(buffer+offset); offset += 4;
        state->players[i].y = read_float_le(buffer+offset); offset += 4;
        state->players[i].hp = read_int32_le(buffer+offset); offset += 4;
        state->players[i].team = read_int32_le(buffer+offset); offset += 4;
        state->players[i].lane = read_int32_le(buffer+offset); offset += 4;
        state->players[i].alive = read_int32_le(buffer+offset); offset += 4;
        state->players[i].gold = read_int32_le(buffer+offset); offset += 4;
        state->players[i].damage = read_int32_le(buffer+offset); offset += 4;
        state->players[i].hero_id = read_int32_le(buffer+offset); offset += 4;
        state->players[i].level = read_int32_le(buffer+offset); offset += 4;
        state->players[i].experience = read_int32_le(buffer+offset); offset += 4;
        for (int j = 0; j < MAX_ITEMS; ++j) {
            state->players[i].items[j].id = read_int32_le(buffer+offset); offset += 4;
            state->players[i].items[j].type = read_int32_le(buffer+offset); offset += 4;
            state->players[i].items[j].value = read_int32_le(buffer+offset); offset += 4;
        }
        state->players[i].is_spectator = read_int32_le(buffer+offset); offset += 4;
        for (int a = 0; a < NUM_ABILITIES; ++a) {
            state->players[i].abilities[a].type = read_int32_le(buffer+offset); offset += 4;
            state->players[i].abilities[a].cooldown = read_int32_le(buffer+offset); offset += 4;
            state->players[i].abilities[a].last_used = read_int32_le(buffer+offset); offset += 4;
            state->players[i].abilities[a].value = read_int32_le(buffer+offset); offset += 4;
        }
    }
    for (int i = 0; i < MAX_TURRETS; ++i) {
        state->turrets[i].id = read_int32_le(buffer+offset); offset += 4;
        state->turrets[i].x = read_float_le(buffer+offset); offset += 4;
        state->turrets[i].y = read_float_le(buffer+offset); offset += 4;
        state->turrets[i].hp = read_int32_le(buffer+offset); offset += 4;
        state->turrets[i].team = read_int32_le(buffer+offset); offset += 4;
        state->turrets[i].lane = read_int32_le(buffer+offset); offset += 4;
        state->turrets[i].alive = read_int32_le(buffer+offset); offset += 4;
    }
    for (int i = 0; i < MAX_MINIONS; ++i) {
        state->minions[i].id = read_int32_le(buffer+offset); offset += 4;
        state->minions[i].x = read_float_le(buffer+offset); offset += 4;
        state->minions[i].y = read_float_le(buffer+offset); offset += 4;
        state->minions[i].hp = read_int32_le(buffer+offset); offset += 4;
        state->minions[i].team = read_int32_le(buffer+offset); offset += 4;
        state->minions[i].lane = read_int32_le(buffer+offset); offset += 4;
        state->minions[i].alive = read_int32_le(buffer+offset); offset += 4;
    }
    for (int i = 0; i < 2; ++i) {
        state->team_scores[i] = read_int32_le(buffer+offset); offset += 4;
    }
    state->win_state = read_int32_le(buffer+offset); offset += 4;
    for (int i = 0; i < MAX_OBSTACLES; ++i) {
        state->obstacles[i].id = read_int32_le(buffer+offset); offset += 4;
        state->obstacles[i].x = read_float_le(buffer+offset); offset += 4;
        state->obstacles[i].y = read_float_le(buffer+offset); offset += 4;
        state->obstacles[i].w = read_float_le(buffer+offset); offset += 4;
        state->obstacles[i].h = read_float_le(buffer+offset); offset += 4;
    }
    for (int i = 0; i < MAX_LEADERBOARD; ++i) {
        state->leaderboard[i].player_id = read_int32_le(buffer+offset); offset += 4;
        state->leaderboard[i].kills = read_int32_le(buffer+offset); offset += 4;
        state->leaderboard[i].deaths = read_int32_le(buffer+offset); offset += 4;
        state->leaderboard[i].assists = read_int32_le(buffer+offset); offset += 4;
        state->leaderboard[i].damage = read_int32_le(buffer+offset); offset += 4;
    }
    for (int i = 0; i < MAX_NEUTRALS; ++i) {
        state->neutrals[i].id = read_int32_le(buffer+offset); offset += 4;
        state->neutrals[i].x = read_float_le(buffer+offset); offset += 4;
        state->neutrals[i].y = read_float_le(buffer+offset); offset += 4;
        state->neutrals[i].hp = read_int32_le(buffer+offset); offset += 4;
        state->neutrals[i].alive = read_int32_le(buffer+offset); offset += 4;
    }
    for (int i = 0; i < MAX_BUFFS; ++i) {
        state->buffs[i].player_id = read_int32_le(buffer+offset); offset += 4;
        state->buffs[i].type = read_int32_le(buffer+offset); offset += 4;
        state->buffs[i].duration = read_int32_le(buffer+offset); offset += 4;
    }
    for (int t = 0; t < 2; ++t) {
        for (int y = 0; y < MAP_HEIGHT; ++y) {
            for (int x = 0; x < MAP_WIDTH; ++x) {
                state->vision[t][y][x] = buffer[offset++];
            }
        }
    }
    state->lobby_state = read_int32_le(buffer+offset); offset += 4;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        state->team_selection[i] = read_int32_le(buffer+offset); offset += 4;
    }
    return offset;
}

size_t pack_gamestate_delta(const DeltaGameStatePacket* delta, unsigned char* buffer, size_t buffer_size) {
    size_t offset = 0;
    if (buffer_size < 8) return 0;
    write_int32_le(buffer+offset, delta->tick); offset += 4;
    write_int32_le(buffer+offset, delta->num_players); offset += 4;
    for (int i = 0; i < delta->num_players; ++i) {
        const DeltaPlayerState* d = &delta->players[i];
        write_int32_le(buffer+offset, d->id); offset += 4;
        write_int32_le(buffer+offset, d->changed_fields); offset += 4;
        if (d->changed_fields & 1) { // pos
            write_float_le(buffer+offset, d->x); offset += 4;
            write_float_le(buffer+offset, d->y); offset += 4;
        }
        if (d->changed_fields & 2) { // hp
            write_int32_le(buffer+offset, d->hp); offset += 4;
        }
        if (d->changed_fields & 4) { // gold
            write_int32_le(buffer+offset, d->gold); offset += 4;
        }
        if (d->changed_fields & 8) { // damage
            write_int32_le(buffer+offset, d->damage); offset += 4;
        }
        if (d->changed_fields & 16) { // level
            write_int32_le(buffer+offset, d->level); offset += 4;
        }
        // Add more fields as needed
    }
    return offset;
}

size_t unpack_gamestate_delta(DeltaGameStatePacket* delta, const unsigned char* buffer, size_t buffer_size) {
    size_t offset = 0;
    if (buffer_size < 8) return 0;
    delta->tick = read_int32_le(buffer+offset); offset += 4;
    delta->num_players = read_int32_le(buffer+offset); offset += 4;
    for (int i = 0; i < delta->num_players; ++i) {
        DeltaPlayerState* d = &delta->players[i];
        d->id = read_int32_le(buffer+offset); offset += 4;
        d->changed_fields = read_int32_le(buffer+offset); offset += 4;
        if (d->changed_fields & 1) { // pos
            d->x = read_float_le(buffer+offset); offset += 4;
            d->y = read_float_le(buffer+offset); offset += 4;
        }
        if (d->changed_fields & 2) { // hp
            d->hp = read_int32_le(buffer+offset); offset += 4;
        }
        if (d->changed_fields & 4) { // gold
            d->gold = read_int32_le(buffer+offset); offset += 4;
        }
        if (d->changed_fields & 8) { // damage
            d->damage = read_int32_le(buffer+offset); offset += 4;
        }
        if (d->changed_fields & 16) { // level
            d->level = read_int32_le(buffer+offset); offset += 4;
        }
        // Add more fields as needed
    }
    return offset;
}

size_t pack_heroselect(const HeroSelectPacket* pkt, unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 8) return 0;
    write_int32_le(buffer+0, pkt->player_id);
    write_int32_le(buffer+4, pkt->hero_id);
    return 8;
}

size_t unpack_heroselect(HeroSelectPacket* pkt, const unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 8) return 0;
    pkt->player_id = read_int32_le(buffer+0);
    pkt->hero_id = read_int32_le(buffer+4);
    return 8;
}

size_t pack_heroban(const HeroBanPacket* pkt, unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 8) return 0;
    write_int32_le(buffer+0, pkt->player_id);
    write_int32_le(buffer+4, pkt->hero_id);
    return 8;
}

size_t unpack_heroban(HeroBanPacket* pkt, const unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 8) return 0;
    pkt->player_id = read_int32_le(buffer+0);
    pkt->hero_id = read_int32_le(buffer+4);
    return 8;
}

size_t pack_abilityupgrade(const AbilityUpgradePacket* pkt, unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 8) return 0;
    write_int32_le(buffer+0, pkt->player_id);
    write_int32_le(buffer+4, pkt->ability_slot);
    return 8;
}

size_t unpack_abilityupgrade(AbilityUpgradePacket* pkt, const unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 8) return 0;
    pkt->player_id = read_int32_le(buffer+0);
    pkt->ability_slot = read_int32_le(buffer+4);
    return 8;
}

size_t pack_skinselect(const SkinSelectPacket* pkt, unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 12) return 0;
    write_int32_le(buffer+0, pkt->player_id);
    write_int32_le(buffer+4, pkt->skin_id);
    write_int32_le(buffer+8, pkt->cosmetic_id);
    return 12;
}

size_t unpack_skinselect(SkinSelectPacket* pkt, const unsigned char* buffer, size_t buffer_size) {
    if (buffer_size < 12) return 0;
    pkt->player_id = read_int32_le(buffer+0);
    pkt->skin_id = read_int32_le(buffer+4);
    pkt->cosmetic_id = read_int32_le(buffer+8);
    return 12;
}

/** @} */
