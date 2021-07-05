#' Reproduce figures 1-2 and replicate figure 3 in
#' doi:10.1038/s41592-019-0702-6
#'
#' It's not clear whether sequence lengths of 1000 are small enough for us to
#' not convert calculations to use log and exp for numeric stability.

options(digits = 2)

## H = heads, T = tails, F = fair, B = biased.
model_ground_truth <- list(
    emis =  matrix(c(.5, .5,
                     .1, .9),
                   ncol = 2, byrow = TRUE,
                   dimnames = list(c("F", "B"),c("H", "T"))),
    trans = matrix(c(.8, .2,
                     .2, .8),
                   ncol = 2, byrow = TRUE,
                   dimnames = list(c("F", "B"), c("F", "B"))))

model_init <- list(
    init = c(F = .5, B = .5),
    emis =  matrix(c(.5, .5,
                     .3, .7),
                   ncol = 2, byrow = TRUE,
                   dimnames = list(c("F", "B"), c("H", "T"))),
    trans = matrix(c(.6, .4,
                     .4, .6),
                   ncol = 2, byrow = TRUE,
                   dimnames = list(c("F", "B"), c("F", "B"))))

obs <- c("H", "H", "T", "T", "T")

#' Return the matrix of forward probabilities for the training sequence.
forward <- function(obs, model) {
    ## Allocate the result.
    mat <- matrix(nrow = nrow(model$trans), ncol = length(obs),
                  dimnames = list(dimnames(model$trans)[[1]], obs))
    ## First column uses initialization values.
    mat[, 1] <- model$init * model$emis[, obs[1]]
    ## Propagate remaining columns.
    for (col in seq_along(obs)[-1]) {
        mat[, col] <- (colSums(mat[, col - 1] * model$trans) *
                       model$emis[, obs[col]])
    }
    mat
}

#' Return the matrix of backward transitions for the training sequence.
backward <- function(obs, model) {
    ## Allocate the result.
    mat <- matrix(nrow = nrow(model$trans), ncol = length(obs) + 1,
                  dimnames = list(dimnames(model$trans)[[1]], c(" ", obs)))
    ## Last column is 1.
    mat[, ncol(mat)] <- 1
    ## Propagate remaining columns.
    for (col in rev(seq_along(obs)[-1])) {
        mat[, col] <- colSums(mat[, col + 1] *
                              model$trans *
                              model$emis[, obs[col]])
    }
    ## Zero column uses initialization values.
    mat[, 1] <- model$init * model$emis[, obs[1]] * mat[, 2]
    mat
}

#' Update emission matrix using forward-backward matrix.
calc_emissions <- function(fw_bw) {
    ## Group probabilities by observation state.
    df <- tibble::as_tibble(t(fw_bw), rownames = "obs")
    ## Sum probabilities by observation state.
    group_sums <- t(
        tibble::column_to_rownames(
                    aggregate(. ~ obs, data = df, FUN = sum), "obs"))
    ## Normalize.
    group_sums / rowSums(fw_bw)
}

#' Update transitions matrix using forward-backward matrix.
calc_transitions <- function(obs, model, fwd, bkw) {
    ## Allocate the result.
    prob <- matrix(0.0, nrow = nrow(fwd) * nrow(fwd), ncol = ncol(fwd) - 1,
                   dimnames = list(
                       apply(rev(
                           expand.grid(c("F", "B"), c("F", "B"))),
                           1, paste0, collapse = ""),
                       paste0(obs[-length(obs)], obs[-1])))
    for (t in seq_along(obs)[-length(obs)]) {
        for (i in rownames(fwd)) {
            for (j in rownames(fwd)) {
                ij <- paste0(i, j)
                ## Calculate probability of:
                ## \xi_t(x_i, x_j) =
                ##   \alpha_t(x_i)
                ##   \hat{T}(x_i, x_j)
                ##   \hat{E}(x_j, y+{t+1})
                ##   \beta_{t+1}(x_j)
                prob[ij, t] <- (
                    fwd[i, t] *
                    model$trans[i, j] *
                    model$emis[j, obs[t + 1]] *
                    bkw[j, t + 1 + 1] # bkw has a 0 column, so we offset our
                                      # index t + 1 by 1.
                )
            }
        }
    }
    ## Sum probabilities by transition state.
    trans <- matrix(rowSums(prob),
                    nrow = nrow(model$trans),
                    ncol = ncol(model$trans),
                    ## I would have assumed that the rows are the "from" and
                    ## columns are the "to" state, but for some reason, the
                    ## transition matrix is interpreted column-major instead of
                    ## row-major.
                    #byrow = TRUE,
                    dimnames = dimnames(model$trans))
    ## Normalize.
    trans / rowSums(trans)
}

#' Single update of Baum-Welch.
baum_welch_single <- function(obs, model) {
    fwd <-  forward(obs, model) # \alpha in the paper.
    bkw <- backward(obs, model) # \beta in the paper.
    stopifnot(all.equal(sum(fwd[, ncol(fwd)]),
                        sum(bkw[, 1])))
    ## Calculate probability of: \alpha_t \beta_t
    fw_bw <- fwd * bkw[, -1]
    list(init = model$init, # Passthrough init for next loop.
         emis = calc_emissions(fw_bw),
         trans = calc_transitions(obs, model, fwd, bkw))
         ## trans = model$trans) # Passthrough for now.
}

#' Baum-Welch loop.
baum_welch <- function(obs_list, model, tol = 0.1, force = FALSE) {
    ## Save trace to plot figure 3.
    trace_emis  <- vector("numeric")
    trace_trans <- vector("numeric")
    ## Reduce typing.
    emis  <- model_ground_truth$emis
    trans <- model_ground_truth$trans
    ## Main iteration loop.
    for (i in seq_along(obs_list)) {
        ## Run a single iteration of Baum-Welch EM.
        obs <- obs_list[[i]]
        model <- baum_welch_single(obs, model)
        ## Check convergence.
        rel_error_emis  <- max(abs(model$emis  -  emis) / emis)
        rel_error_trans <- max(abs(model$trans - trans) / trans)
        #message(sprintf("%2d: %.4f", i, rel_error_emis))
        #print(model[-1])
        trace_emis  <- c(trace_emis,  rel_error_emis)
        trace_trans <- c(trace_trans, rel_error_trans)
        if (! force & rel_error_emis <= tol & rel_error_trans <= tol) {
            message(sprintf("Converged after %d iterations.", i))
            break()
        }
    }
    if (force) {
        message(sprintf("Forced %d iterations as requested.", i))
    }
    return(list(model = model, trace_emis = trace_emis, trace_trans = trace_trans))
}

## Print out values.
model_ground_truth
model_init
(fwd <-  forward(obs, model_init))
(bkw <- backward(obs, model_init))
(fw_bw <- fwd * bkw[, -1])
baum_welch_single(obs, model_init)

## Simulate from the ground truth HMM.
set.seed(99) ## 12340, 123, 12345
obs_list <- list()
## The paper required 156k training values; so generate a bit more.
for (o in seq(1, 300)) {
    ## Generate the initial hidden value.
    latent <- sample(c("F", "B"), 1, prob = c(0.5, 0.5))
    ## Generate the corresponding observation.
    obs_1k <- vector("character", 1000L)
    prob <- model_ground_truth$emis[latent, ]
    obs_1k[1] <- sample(c("H", "T"), size = 1, prob = prob)
    ## Generate the subsequent hidden value and corresponding observations.
    for (i in seq_along(obs_1k)[-1]) {
        prob <- model_ground_truth$trans[latent, ]
        latent <- sample(c("F", "B"), size = 1, prob = prob)
        prob <- model_ground_truth$emis[latent, ]
        obs_1k[i] <- sample(c("H", "T"), size = 1, prob = prob)
    }
    ## Collect the generated observations.
    obs_list[[o]] <- obs_1k
}
## Only 1.6 MB of training data.
pryr::object_size(obs_list)

## Single test iteration.
baum_welch_single(obs_1k, model_init)

## Long forced run for plotting figure 3.
(bw <- baum_welch(obs_list, model_init, force = TRUE))

## Figure 3.
library(tidyverse)
df <-
    as_tibble(bw[c("trace_emis", "trace_trans")]) %>%
    mutate(i = row_number()) %>%
    gather(-i, key = "trace", value = "err") %>%
    separate(trace, c(NA, "trace"))
ggplot(df, aes(i, err, color = trace)) +
    geom_line() +
    geom_hline(yintercept = 0.01, linetype = "dashed") +
    scale_y_continuous(breaks = c(.4, .3, .2, .1, .05, .01, .0025),
                       trans = "log") +
    scale_color_manual(values = c(emis = "black", trans = "skyblue3"),
                       ## See ?plotmath for this R-specific LaTeX syntax.
                       labels = c(expression(hat(E)),
                                  expression(hat(T)))) +
    labs(title = paste("Accuracy of HMM parameter estimates improves",
                       "with larger training sets"),
         x = "Ensemble size, n",
         y = "Maximum relative error") +
    theme_bw()
