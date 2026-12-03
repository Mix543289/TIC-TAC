#include "../../include/push_swap.h"

void	app_run(t_app *app)
{
	dispatcher(app);
	if (app->options.bench)
		bench_report(&app->stats, app->options.mode);
}
