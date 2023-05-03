#include "lib.h"

void	*ft_memset(void *b, int c, size_t len)
{
	unsigned char	uc;
	void			*p;

	uc = c;
	p = b;
	while (len--)
		*(unsigned char *)p++ = uc;
	return (b);
}