struct cell { signed char c; };

int main(void)
{
	struct cell s;
	struct cell* p = &s;
	s.c = 0;
	if(--p->c != -1) return 1;
	return p->c != s.c;
}
