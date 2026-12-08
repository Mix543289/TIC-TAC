cc -Wall -Wextra -Werror -Iinclude -Ilibft src/**/*.c libft/libft.a -o push_swap

./push_swap --adaptive --bench $(shuf -i 1-500) > /dev/null
