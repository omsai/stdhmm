#' Use an off-the-shelf package where Baum-Welch actually works.

library(HMM)

#' TSS HMM model from doi:10.1038/ng.3142 supp. fig. 2

states <- c("B", "N1", "N2", "N3", "P1", "P2", "P3")
emissions <- c("no signal", "enriched", "depleted")
start <- c(0, 0.5, 0, 0, 0.5, 0, 0)

expected <- initHMM(
    states, emissions, start,
    transProbs = t(matrix(
        c(0.99, 0.005, 0.0, 0.0, 0.005, 0.0, 0.00,
          0.00, 0.000, 1.0, 0.0, 0.000, 0.0, 0.00,
          0.00, 0.000, 0.5, 0.5, 0.000, 0.0, 0.00,
          1.00, 0.000, 0.0, 0.0, 0.000, 0.0, 0.00,
          0.00, 0.000, 0.0, 0.0, 0.500, 0.5, 0.00,
          0.00, 0.000, 0.0, 0.0, 0.450, 0.1, 0.45,
          0.50, 0.000, 0.0, 0.0, 0.000, 0.0, 0.50), 7)),
    emissionProbs = t(matrix(
        c(0.90, 0.05, 0.05,
          0.09, 0.90, 0.01,
          0.09, 0.90, 0.01,
          0.09, 0.90, 0.01,
          0.10, 0.45, 0.45,
          0.10, 0.45, 0.45,
          0.10, 0.45, 0.45), 7)))

init <- initHMM(
    states, emissions, start,
    transProbs = t(matrix(
        c(0.9, 0.05, 0.0, 0.0, 0.05, 0.0, 0.00,
          0.0, 0.00, 1.0, 0.0, 0.00, 0.0, 0.00,
          0.0, 0.00, 0.5, 0.5, 0.00, 0.0, 0.00,
          1.0, 0.00, 0.0, 0.0, 0.00, 0.0, 0.00,
          0.0, 0.00, 0.0, 0.0, 0.50, 0.5, 0.00,
          0.0, 0.00, 0.0, 0.0, 0.45, 0.1, 0.45,
          0.5, 0.00, 0.0, 0.0, 0.00, 0.0, 0.50), 7)),
    emissionProbs = t(matrix(
        c(0.80, 0.10, 0.10,
          0.09, 0.70, 0.21,
          0.09, 0.70, 0.21,
          0.09, 0.70, 0.21,
          0.15, 0.40, 0.45,
          0.15, 0.40, 0.45,
          0.15, 0.40, 0.45), 7)))

#' Intermediate value generation
n_obs <- 100
set.seed(6)
system.time(sim <- simHMM(expected, n_obs))
system.time(bw <- baumWelch(init, sim$observation, maxIterations = 1))
bw
as.integer(factor(sim$states, states)) - 1

#' Convergence
n_obs <- 10000
set.seed(123)
system.time(sim <- simHMM(expected, n_obs))
system.time(bw <- baumWelch(init, sim$observation, maxIterations = 1))
bw

#' Stability.
n_obs <- 10000
set.seed(123)
system.time(sim <- simHMM(expected, n_obs))
system.time(bw <- baumWelch(expected, sim$observation, ## maxIterations = 1
                            ))
bw

#' Coin-flip model from doi:10.1038/s41592-019-0702-6

states <- c("F", "B")    # Fair, Biased
emissions <- c("H", "T") # Heads, Tails

(init <- initHMM(
     states, emissions,
     transProbs = matrix(
         c(.6, .4,
           .4, .6), 2),
     emissionProbs = matrix(
         c(.5, .3,
           .5, .7), 2)))

#' Figure 2
bw <- baumWelch(init, c("H", "H", "T", "T", "T"), 1)

n_obs <- 10000
expected <- initHMM(
    states, emissions,
    transProbs = matrix(
        c(.8, .2,
          .2, .8), 2),
    emissionProbs = matrix(
        c(.5, .1,
          .5, .9), 2))
set.seed(123)
system.time(sim <- simHMM(expected, n_obs))
system.time(bw <- baumWelch(init, sim$observation, maxIterations = 200))
bw
