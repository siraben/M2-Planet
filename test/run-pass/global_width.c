signed char byte;
int values[] = { 3, 7 };

int main(void)
{
	static short saved;
	saved = -1;
	if(saved != -1) return 1;
	if(--byte != -1) return 2;
	if(byte != -1) return 3;
	if(++*(values + 1) != 8) return 4;
	return values[1] != 8;
}
