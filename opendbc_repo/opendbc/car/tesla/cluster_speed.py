"""Match Tesla's displayed speed to the cruise set speed under Alpha longitudinal.

DI_digitalSpeed is the cluster set speed. With openpilot longitudinal, Tesla stays
pcmCruise, so longitudinal_planner targets carState.vCruise — cruiseState.speed —
against vEgo (DI_vehicleSpeed). vEgoCluster and cruiseState.speedCluster are display
fields and do not change that target. DI_uiSpeed reads a few km/h high of
DI_vehicleSpeed, so tracking the set speed directly makes the Tesla screen show
82–83 at a set speed of 80.

Scale cruiseState.speed by DI_vehicleSpeed / DI_uiSpeed. Leave speedCluster as the
unscaled set speed and leave vEgo as the physical speed used by lateral and longitudinal.
"""

import math

# carState / control loop period. Duplicated so this module does not import opendbc.car.
DT_CTRL = 0.01

# DI_uiSpeed is 8-bit, scale 1. 255 is DI_UI_SPEED_SNA; the signal range stops at 254.
DI_UI_SPEED_SNA = 255
# DI_vehicleSpeed is 12-bit, scale 0.08 km/h, offset -40. Raw 4095 is SNA (287.6 km/h).
# The signal's physical maximum is 285 km/h.
DI_VEHICLE_SPEED_MAX_KPH = 285.0

# EU indicated speed may read high by about 10% + 4 km/h. Never target faster than the
# set speed (ratio > 1), and don't let one bad sample cut the target by more than this.
CLUSTER_TRUE_RATIO_MIN = 0.85
CLUSTER_TRUE_RATIO_MAX = 1.0
# DI_uiSpeed is an integer display unit. Below this, ±1 unit moves the ratio enough
# to jump the set speed, so hold the last ratio learned at higher speed.
CLUSTER_RATIO_MIN_SPEED_MS = 10.0  # 36 km/h
CLUSTER_RATIO_TAU_S = 1.0


class ClusterSpeedRatio:
  """Smoothed true/displayed speed. Starts at 1 so a cold start does not rescale."""

  def __init__(self, dt: float = DT_CTRL, tau: float = CLUSTER_RATIO_TAU_S):
    self.ratio = 1.0
    self._dt = dt
    self._tau = tau

  def update(self, v_true_ms: float, v_ui_ms: float | None) -> float:
    sample = _ratio_sample(v_true_ms, v_ui_ms)
    if sample is None:
      return self.ratio
    alpha = self._dt / (self._tau + self._dt)
    self.ratio += alpha * (sample - self.ratio)
    self.ratio = min(max(self.ratio, CLUSTER_TRUE_RATIO_MIN), CLUSTER_TRUE_RATIO_MAX)
    return self.ratio


def ui_speed_ms(ui_speed: float, unit_to_ms: float | None) -> float | None:
  """Parsed DI_uiSpeed to m/s. None when the unit is unknown or the value is SNA."""
  if unit_to_ms is None or not math.isfinite(ui_speed) or not math.isfinite(unit_to_ms):
    return None
  if not 0.0 <= ui_speed < DI_UI_SPEED_SNA:
    return None
  return ui_speed * unit_to_ms


def update_cruise_speeds(digital_speed: float, to_ms: float | None, v_true_ms: float,
                         v_ui_ms: float | None, ratio: ClusterSpeedRatio, op_long: bool) -> tuple[float, float]:
  """Return (cruiseState.speed, cruiseState.speedCluster) in m/s.

  speedCluster is the cluster set speed. speed is that value times the displayed-speed
  ratio only while openpilot is commanding longitudinal.
  """
  if to_ms is None or not math.isfinite(to_ms) or not math.isfinite(digital_speed):
    return 0.0, 0.0

  cluster_ms = max(float(digital_speed) * float(to_ms), 1e-3)
  if not op_long:
    return cluster_ms, cluster_ms
  return max(cluster_ms * ratio.update(v_true_ms, v_ui_ms), 1e-3), cluster_ms


def _ratio_sample(v_true_ms: float, v_ui_ms: float | None) -> float | None:
  if v_ui_ms is None or not math.isfinite(v_true_ms) or not math.isfinite(v_ui_ms):
    return None
  if v_true_ms * 3.6 > DI_VEHICLE_SPEED_MAX_KPH:
    return None
  if v_true_ms < CLUSTER_RATIO_MIN_SPEED_MS or v_ui_ms < CLUSTER_RATIO_MIN_SPEED_MS or v_ui_ms <= 0.0:
    return None
  raw = v_true_ms / v_ui_ms
  if not math.isfinite(raw) or raw <= 0.0:
    return None
  return min(max(raw, CLUSTER_TRUE_RATIO_MIN), CLUSTER_TRUE_RATIO_MAX)
