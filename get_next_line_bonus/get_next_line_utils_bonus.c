#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
    size_t  i;
    i=0;
    while(s[i])
        i++;
    return (i);
}
char	*ft_strchr(const char *s, int c)
{
    if(!s)
        return (NULL);
    while(*s)
    {
        if(*s == (char)c)
            return ((char *)s);
        s++;
    }
    if(c == '\0')
        return ((char *)s);
    return (NULL); 
}
char	*ft_strjoin(char const *s1, char const *s2)
{
    char *join;
    char *ptr;
    if (!s1)
        s1 = "";
    if (!s2)
        s2 = "";
    ptr = malloc(ft_strlen(s1)+ft_strlen(s2) + 1);
    if(!ptr)
        return (NULL);
    join = ptr;
    while(*s1)
    {
        *join = *s1;
        join++;
        s1++;
    }
    while(*s2)
    {
        *join = *s2;
        join++;
        s2++;
    }
    *join = '\0';
    return(ptr);
}
