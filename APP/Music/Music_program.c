/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    Music_program     ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"

#include "Buzzer_interface.h"
#include "HMI_interface.h"

#include "Music_interface.h"

/*Note structure: frequency in Hz and duration in milliseconds*/
typedef struct
{
	u16 FrequencyHz;
	u16 DurationMs;

}Music_Note_t;

/*Simple melody played when user selects "Play music" from menu*/
static const Music_Note_t Music_kaMelody[] =
{
	{262, 250},
	{294, 250},
	{330, 250},
	{349, 250},
	{392, 500},
	{349, 250},
	{330, 250},
	{294, 250},
	{262, 500}
};

#define MUSIC_MELODY_SIZE		9

void Music_voidPlay(void)
{
	u8 Local_u8NoteIndex = 0;

	HMI_voidSendLine("Playing music...");

	/*Play each note in the melody sequence*/
	for(Local_u8NoteIndex = 0; Local_u8NoteIndex < MUSIC_MELODY_SIZE; Local_u8NoteIndex++)
	{
		Buzzer_voidPlayTone(Music_kaMelody[Local_u8NoteIndex].FrequencyHz,
							Music_kaMelody[Local_u8NoteIndex].DurationMs);
	}

	HMI_voidSendLine("Music finished");
}
