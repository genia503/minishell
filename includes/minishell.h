/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evassili <evassili@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 14:56:06 by evassili          #+#    #+#             */
/*   Updated: 2025/10/21 20:35:43 by evassili         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <signal.h>
# include <limits.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <signal.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <sys/stat.h>
# include <errno.h>

extern volatile sig_atomic_t	g_signal;

typedef enum e_redir_type
{
	REDIR_IN,
	REDIR_OUT,
	REDIR_APPEND,
	REDIR_HEREDOC
}	t_redir_type;

typedef struct s_redir
{
	t_redir_type	type;
	char			*file;
	struct s_redir	*next;
}	t_redir;

typedef struct s_token
{
	char		**args;
	int			count;
	t_redir		*redirs;
}	t_token;

typedef struct s_shell
{
	char	**env;
	int		exit_code;
	int		env_size;
}	t_shell;

typedef struct s_cmd
{
	char			**args;
	int				count;
	t_redir			*redirs;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_pipeline
{
	t_cmd	*cmds;
	int		cmd_count;
}	t_pipeline;

typedef struct s_pipe_data
{
	t_cmd		*cmd;
	t_shell		*shell;
	int			prev_fd;
	int			pipefd[2];
	int			is_last;
}	t_pipe_data;

typedef struct s_exec_data
{
	char	**args;
	t_shell	*shell;
	char	*cmd_path;
	t_redir	*redirs;
}	t_exec_data;

size_t			ft_strlen(const char *s);
char			*ft_strdup(const char *s);
void			*ft_memset(void *s, int c, size_t n);
int				ft_isalpha(int c);
int				ft_isdigit(int c);
int				ft_isalnum(int c);
int				ft_atoi(const char *nptr);
size_t			ft_strlcpy(char *dst, const char *src, size_t size);
size_t			ft_strlcat(char *dst, const char *src, size_t size);
char			*ft_strchr(const char *s, int c);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
char			*ft_strjoin(char const *s1, char const *s2);
char			**ft_split(const char *s, char c);
char			*ft_substr(char const *s, unsigned int start, size_t len);
char			*ft_itoa(int n);
void			*ft_calloc(size_t count, size_t size);
t_token			*tokenize(char *line, t_shell *shell);
void			free_tokens(t_token *tokens);
int				builtin_exit(char **args, t_shell *shell);
int				builtin_pwd(char **args);
int				builtin_env(char **args, t_shell *shell);
int				builtin_echo(char **args);
int				is_builtin(char **args);
int				execute_builtin(char **args, t_shell *shell);
int				execute_external(char **args, t_shell *shell, t_redir *redirs);
void			execute(t_token *tokens, t_shell *shell);
char			*find_command(char *cmd, t_shell *shell);
char			*extract_word_quotes(char **str, t_shell *shell);
int				has_unclosed_quote(char *line);
char			*expand_variables(char *str, t_shell *shell);
char			*get_var_value(char *var_name, t_shell *shell);
int				get_var_name_len(char *str);
char			*build_expanded(char *s, char *val, int *i, int vlen);
char			**dup_env(char **env);
void			free_env(char **env);
int				builtin_cd(char **args, t_shell *shell);
int				builtin_export(char **args, t_shell *shell);
int				builtin_unset(char **args, t_shell *shell);
int				find_var_index(char *var, t_shell *shell);
int				add_or_update_var(char *arg, t_shell *shell);
t_redir			*create_redir(t_redir_type type, char *file);
void			extract_redirs(t_token *tokens);
int				apply_heredoc(char *delimiter, t_shell *shell);
int				apply_redirections(t_redir *redirs, t_shell *shell);
void			add_redir(t_redir **head, t_redir *new_redir);
int				apply_redir_in(char *file);
int				apply_redir_out(char *file, int append);
void			free_redirs(t_redir *redirs);
int				is_redir(char *str);
t_redir_type	get_redir_type(char *str);
t_cmd			*create_cmd(char *segment, t_shell *shell);
t_pipeline		*parse_pipeline(char *line, t_shell *shell);
void			free_pipeline(t_pipeline *pipeline);
int				execute_pipeline(t_pipeline *pipeline, t_shell *shell);
char			*extract_cmd_segment(char **line);
int				count_pipes(char *line);
pid_t			fork_and_exec(t_pipe_data *data);
void			execute_line(t_pipeline *pipeline, t_shell *shell);
void			setup_signals_interactive(void);
void			setup_signals_exec(void);
void			setup_signals_heredoc(void);
void			print_error(char *prefix, char *arg, char *suffix);
int				handle_cmd_not_found(char *cmd);
void			setup_signals_wait(void);
char			*process_heredoc(char *delimiter, t_shell *shell);
void			restore_fds(int saved[2]);

#endif
