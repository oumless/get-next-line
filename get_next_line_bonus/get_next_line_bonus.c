/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   get_next_line.c                                   :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: ourhoutt <ourhoutt@student.1337.ma>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/09 13:15:03 by ourhoutt         #+#    #+#              */
/*   Updated: 2026/12/09 13:15:04 by ourhoutt        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_until_newline(int fd, char *stash)
{
    char *buffer;
    char *temp;
    ssize_t bytes_read;
    
    buffer = malloc(BUFFER_SIZE + 1);
    if(!buffer)
        return (free(stash), NULL);
    while(!ft_strchr(stash, '\n'))
    {
        bytes_read = read(fd, buffer, BUFFER_SIZE);
        if(bytes_read == -1)
            return (free(buffer), free(stash), NULL);
        if(bytes_read == 0)
                break;
        buffer[bytes_read] = '\0';
        temp = ft_strjoin(stash, buffer);
        if(!temp)
            return (free(buffer), free(stash), NULL);
        free(stash);
        stash = temp;
    }
    free(buffer);
    return (stash);
}
static char	*extract_line(char *stash)
{
    char *line;
    size_t count;
    size_t i;

    if(stash == NULL || *stash == '\0')
            return(NULL);
    count = 0;
    while(stash[count] && stash[count] != '\n')
        count++;
    if(stash[count]== '\n')
        count++;
    line = malloc(count + 1);
    if(!line)
        return (NULL);
    i =0;
    while(i < count)
    {
        line[i] = stash[i];
        i++;
    }
    line[i] = '\0';
    return (line);
}
static char	*update_stash(char *stash)
{
    char *new_stash;
    size_t i;
    size_t j;

    i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i] || !stash[i + 1])
		return (free(stash), NULL);
	i++;
    new_stash = malloc(ft_strlen(stash + i) + 1);
    if (!new_stash)
        return(free(stash), NULL);
    j = 0;
    while (stash[i + j])
    {
        new_stash[j] = stash[i+j];
        j++;
    }
    new_stash[j] = '\0';
    free(stash);
    return (new_stash);
}
char	*get_next_line(int fd)
{
	static char	*stash[MAX_FD];
	char		*line;

    if(fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
        return (NULL);
    stash[fd] = read_until_newline(fd, stash[fd]);
    if(!stash[fd])
        return(NULL);
    line = extract_line(stash[fd]);
    if(!line)
    {
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
    stash[fd] = update_stash(stash[fd]);
    return(line);
}
