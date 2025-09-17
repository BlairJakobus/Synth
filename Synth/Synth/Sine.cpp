#include <cmath>
#include <stdint.h>

#define twoPI 6.28318530717958 


int16_t* gen(float freq, uint32_t dur, float vol = 1.0);

int main(int argc, const char* argv[]) {

	int16_t* buff = gen(440, 3);
	/*Do something with it Hä?*/
	delete[]buff;
}

struct waveheader
{
	uint8_t riff_id[4];
	uint32_t riff_size;
	uint8_t wavetype[4];
	uint8_t fmt_id[4];
	uint32_t fmt_size;
	uint16_t fmt_code;
	uint16_t channels;
	uint32_t samplerate;
	uint32_t byterate;
	uint16_t align;
	uint16_t bits;
	uint8_t wave_id[4];
	uint32_t wave_size;
};

//void writeWav(std::string fname,int16_t * buff, uint32_t dur, uint16_t sr, uint8_t ch)
//{
	//waveheader wh;
	//memcpy(wh.riff_id, "RIFF", 4 * sizeof(uint8_t));
	//memcpy(wh.wavetype, "WAVE", 4 * sizeof(uint8_t));
	//memcpy(wh.fmt_id, "fmt", 4 * sizeof(uint8_t));
	//wh.fmt_size = 16;
	//wh.fmt_code = 1;
	//wh.channels = (uint16_t)ch;
	//wh.samplerate = sr;
	//wh.bits = 16;
	//wh.align = (wh.channels * wh.bits) / 8;
	//wh.byterate = (wh.samplerate * wh.align);
	//memcpy(wh.wave_id, "data", 4 * sizeof(uint8_t));
	//uint32_t total_samples = sr * dur;
	//uint32_t byte_total = total_samples * 2 * ch;
	//wh.riff_size = byte_total + sizeof(wh) - 8;
	//wh.wave_size = byte_total;
	//total_samples *= 2;
	//int16_t* end_buffer = new int16_t[total_samples];
	//for (uint32_t n = 0; n < total_samples; n + 2)
	//{
	//	int16_t val = buff[n / 2];
	//	end_buffer[n] = val;
	//	end_buffer[n + 1] = val;
	//}
	//std::ofstream f;
	//f.open(fname, std::ios::binary | std::ios::trunc);
	//if(!f.write(reinterpret_cast(&wh),sizeof(wh)) ||
	//	!f.write(reinterpret_cast(end_buffer), byte_total))
//throw std::runtime_error("Thy digital oscillation datum did not write properly!");
//delete[]end_buffer;
//}


int16_t* gen(float freq, uint32_t dur, float vol)
{
	uint32_t samplerate = 44100;
	double phase = 0;
	double phaseincr = twoPI / samplerate * freq;
	uint32_t total_samples = samplerate * dur;
	int16_t* buffer = new int16_t[total_samples]; 

	for (int i = 0; i < total_samples; i++)
	{
		buffer[i] = 32767 * (sin(phase) * vol);
		phase += phaseincr;
		if (phase >= twoPI) phase -= twoPI;
	}
			return buffer;
		}
	
