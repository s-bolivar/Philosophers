/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbolivar <sbolivar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/26 14:23:28 by druina            #+#    #+#             */
/*   Updated: 2025/05/09 09:51:42 by sbolivar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	error_message(void)
{
	printf("\033[31mWrong argument, try: \033[0m");
	printf("./Phylo [number of philosophers (max 200)] [time to die]");
	printf(" [time to eat] [time to sleep] ");
	printf("\033[32m[number of times each philosopher must eat]\033[0m\n");
	printf("\t\t\t\t\t\t\t\t\t\t\t\t            ");
	printf("\033[32m--------------------------------------------\033[0m\n");
	printf("\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t         \033[32m^\033[0m\n");
	printf("\t\t\t\t\t\t\t\t\t\t\t\t\t\t \033[32m(OPTIONAL)------'\033[0m\n");
	return (1);
}

int	check_arguments(int ac, char **av)
{
	int	i;
	int	counter;
	int	res;

	res = 0;
	i = 1;
	if (!av[i])
		res = error_message();
	while (av[i])
	{
		counter = 0;
		while (av[i][counter])
		{
			if (av[i][counter] < '0' || av[i][counter] > '9' || ac <= 4
			|| ac > 6 || ft_atoi(av[i]) < 1 || ft_atoi(av[1]) > 200
				|| av[1][0] == '\0')
			{
				res = error_message();
				return (res);
			}
			counter++;
		}
		i++;
	}
	return (res);
}

int	main(int ac, char **av)
{
	t_program		program;
	t_philo			philos[PHILO_MAX];
	pthread_mutex_t	forks[PHILO_MAX];

	if (check_arguments(ac, av))
		return (1);
	init_program(&program, philos);
	init_forks(forks, ft_atoi(av[1]));
	init_philos(philos, &program, forks, av);
	thread_create(&program, forks);
	destory_all(NULL, &program, forks);
	return (0);
}
