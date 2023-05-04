#include "lib.h"

char	*ft_strdup(const char *s1)
{
	char	*s2;
	char	*p;

	s2 = (char *) malloc (sizeof(char) * (ft_strlen(s1) + 1));
	if (!s2)
		return (0);
	p = s2;
	while (*s1)
		*p++ = *s1++;
	*p = 0;
	return (s2);
}