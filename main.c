#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "get_next_line.h"

#define GREEN "\033[32m"
#define RED   "\033[31m"
#define RESET "\033[0m"

static int	g_ok;
static int	g_ko;

static void	write_file(const char *path, const char *content)
{
    int	fd;

    fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
        return ;
    write(fd, content, strlen(content));
    close(fd);
}

/* affiche une chaine en rendant \n visible */
static void	show(const char *s)
{
    int	i;

    if (!s)
    {
        printf("NULL");
        return ;
    }
    printf("\"");
    i = 0;
    while (s[i])
    {
        if (s[i] == '\n')
            printf("\\n");
        else
            printf("%c", s[i]);
        i++;
    }
    printf("\"");
}

/* attendu : tableau de chaines terminé par NULL */
static void	run_test(const char *title, const char *content,
        const char **expected)
{
    int		fd;
    char	*line;
    int		i;
    int		ok;

    printf("\n=== %s ===\n", title);
    write_file("tmp.txt", content);
    fd = open("tmp.txt", O_RDONLY);
    ok = 1;
    i = 0;
    while (1)
    {
        line = get_next_line(fd);
        printf("appel %d | attendu : ", i + 1);
        show(expected[i]);
        printf(" | recu : ");
        show(line);
        if ((line == NULL && expected[i] == NULL)
            || (line && expected[i] && !strcmp(line, expected[i])))
            printf("  " GREEN "OK" RESET "\n");
        else
        {
            printf("  " RED "KO" RESET "\n");
            ok = 0;
        }
        free(line);
        if (expected[i] == NULL || line == NULL)
            break ;
        i++;
    }
    close(fd);
    if (ok)
        g_ok++;
    else
        g_ko++;
}

int	main(void)
{
    const char	*e1[] = {"le\n", "monde\n", "est\n", "gentil\n", NULL};
    const char	*e2[] = {"le\n", "monde\n", "est\n", "mechant", NULL};
    const char	*e3[] = {NULL};
    const char	*e4[] = {"a\n", "\n", "b\n", NULL};
    const char	*e5[] = {"\n", NULL};
    char		*line;

    run_test("4 lignes avec \\n final", "le\nmonde\nest\ngentil\n", e1);
    run_test("sans \\n final", "le\nmonde\nest\nmechant", e2);
    run_test("fichier vide", "", e3);
    run_test("ligne vide au milieu", "a\n\nb\n", e4);
    run_test("un seul \\n", "\n", e5);
    printf("\n=== fd invalide (-1) ===\n");
    line = get_next_line(-1);
    printf("attendu : NULL | recu : ");
    show(line);
    if (line == NULL)
    {
        printf("  " GREEN "OK" RESET "\n");
        g_ok++;
    }
    else
    {
        printf("  " RED "KO" RESET "\n");
        g_ko++;
    }
    free(line);
    printf("\n--------------------------------\n");
    printf("Resultat : " GREEN "%d OK" RESET " / " RED "%d KO" RESET "\n",
        g_ok, g_ko);
    unlink("tmp.txt");
    return (g_ko != 0);
}
