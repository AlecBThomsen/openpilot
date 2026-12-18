import math
import unittest
from pathlib import Path

from opendbc.car.tesla.cluster_speed import (
  CLUSTER_RATIO_MIN_SPEED_MS,
  CLUSTER_TRUE_RATIO_MAX,
  CLUSTER_TRUE_RATIO_MIN,
  DI_UI_SPEED_SNA,
  DI_VEHICLE_SPEED_MAX_KPH,
  ClusterSpeedRatio,
  ui_speed_ms,
  update_cruise_speeds,
)

KPH = 1.0 / 3.6
MPH = 1.609344 * KPH
# DI_vehicleSpeed / DI_uiSpeed pairs from European cluster readings, and the set speed.
SETTLE_FRAMES = 2500  # 25 s at 100 Hz; the ratio filter is fully settled


def _kph(speed_ms: float) -> float:
  return speed_ms / KPH


def _settle(digital: float, to_ms: float | None, v_true: float, v_ui: float | None, op_long: bool = True,
            frames: int = SETTLE_FRAMES, ratio: ClusterSpeedRatio | None = None) -> tuple[float, float, ClusterSpeedRatio]:
  ratio = ClusterSpeedRatio() if ratio is None else ratio
  speed_ms, cluster_ms = 0.0, 0.0
  for _ in range(frames):
    speed_ms, cluster_ms = update_cruise_speeds(digital, to_ms, v_true, v_ui, ratio, op_long)
  return speed_ms, cluster_ms, ratio


class TestClusterSpeedSignals(unittest.TestCase):
  def test_dbc_speed_definitions(self):
    # 0 is MPH and 1 is KPH on both signals. DI_uiSpeed 255 is SNA; DI_vehicleSpeed 4095 is SNA.
    dbc = (Path(__file__).resolve().parents[3] / "dbc" / "tesla_model3_party.dbc").read_text()
    self.assertIn('SG_ DI_uiSpeedUnits : 32|1@1+ (1,0) [0|1]', dbc)
    self.assertIn('SG_ DI_uiSpeed : 24|8@1+ (1,0) [0|254]', dbc)
    self.assertIn('SG_ DI_vehicleSpeed : 12|12@1+ (0.08,-40) [-40|285] "kph"', dbc)
    self.assertIn('SG_ DI_speedUnits : 24|1@1+ (1,0) [0|0]', dbc)
    self.assertIn('SG_ DI_digitalSpeed : 15|9@1+ (0.5,0) [0|0] "speed"', dbc)
    self.assertIn('VAL_ 599 DI_uiSpeedUnits 0 "DI_SPEED_MPH" 1 "DI_SPEED_KPH"', dbc)
    self.assertIn('VAL_ 599 DI_uiSpeed 255 "DI_UI_SPEED_SNA"', dbc)
    self.assertIn('VAL_ 599 DI_vehicleSpeed 4095 "SNA"', dbc)
    self.assertIn('VAL_ 646 DI_speedUnits 0 "MPH" 1 "KPH"', dbc)
    # Raw SNA decodes to 287.6 kph, above the 285 kph physical maximum.
    self.assertAlmostEqual(4095 * 0.08 - 40.0, 287.6, places=6)
    self.assertGreater(4095 * 0.08 - 40.0, DI_VEHICLE_SPEED_MAX_KPH)

  def test_ui_speed_units_and_sna(self):
    self.assertAlmostEqual(ui_speed_ms(80, KPH), 80 * KPH)
    self.assertAlmostEqual(ui_speed_ms(50, MPH), 50 * MPH)
    self.assertAlmostEqual(ui_speed_ms(0, KPH), 0.0)
    self.assertAlmostEqual(ui_speed_ms(DI_UI_SPEED_SNA - 1, KPH), 254 * KPH)
    self.assertIsNone(ui_speed_ms(DI_UI_SPEED_SNA, KPH))
    self.assertIsNone(ui_speed_ms(DI_UI_SPEED_SNA, MPH))
    self.assertIsNone(ui_speed_ms(-1, KPH))
    self.assertIsNone(ui_speed_ms(80, None))
    self.assertIsNone(ui_speed_ms(float("nan"), KPH))


class TestCruiseTarget(unittest.TestCase):
  def test_set_80_targets_about_78_kph(self):
    # Steady cluster reading. speedCluster stays 80; the longitudinal target is the true speed.
    cases = (
      (78.0, 80.5, 80.0 * 78.0 / 80.5),
      (80.0, 82.0, 80.0 * 80.0 / 82.0),
    )
    for v_true_kph, v_ui_kph, expected_kph in cases:
      speed_ms, cluster_ms, ratio = _settle(80.0, KPH, v_true_kph * KPH, v_ui_kph * KPH)
      self.assertAlmostEqual(_kph(cluster_ms), 80.0, places=6)
      self.assertAlmostEqual(_kph(speed_ms), expected_kph, delta=0.02)
      self.assertAlmostEqual(_kph(speed_ms), 78.0, delta=0.5)
      self.assertAlmostEqual(ratio.ratio, v_true_kph / v_ui_kph, delta=1e-4)
      # Planner compares this m/s target to vEgo. vEgo itself is not rescaled here.
      self.assertAlmostEqual(speed_ms, expected_kph * KPH, delta=0.02 * KPH)

  def test_set_78_uses_same_ratio(self):
    speed_ms, cluster_ms, _ = _settle(78.0, KPH, 80.0 * KPH, 82.0 * KPH)
    self.assertAlmostEqual(_kph(cluster_ms), 78.0, places=6)
    self.assertAlmostEqual(_kph(speed_ms), 78.0 * 80.0 / 82.0, delta=0.02)

  def test_mph_set_speed(self):
    # 50 mph set, cluster reading 50 mph, true speed 48 mph → target 48 mph. Above the learn threshold.
    self.assertGreater(48.0 * MPH, CLUSTER_RATIO_MIN_SPEED_MS)
    speed_ms, cluster_ms, ratio = _settle(50.0, MPH, 48.0 * MPH, 50.0 * MPH)
    self.assertAlmostEqual(cluster_ms / MPH, 50.0, places=5)
    self.assertAlmostEqual(speed_ms / MPH, 48.0, delta=0.02)
    self.assertAlmostEqual(ratio.ratio, 48.0 / 50.0, delta=1e-4)

  def test_stock_long_does_not_scale(self):
    speed_ms, cluster_ms, ratio = _settle(80.0, KPH, 78.0 * KPH, 80.5 * KPH, op_long=False)
    self.assertAlmostEqual(_kph(speed_ms), 80.0, places=6)
    self.assertAlmostEqual(_kph(cluster_ms), 80.0, places=6)
    self.assertEqual(ratio.ratio, 1.0)

  def test_standstill_and_low_speed_hold_ratio(self):
    ratio = ClusterSpeedRatio()
    speed_ms, cluster_ms, _ = _settle(80.0, KPH, 0.0, 0.0, ratio=ratio, frames=200)
    self.assertEqual(ratio.ratio, 1.0)
    self.assertAlmostEqual(_kph(speed_ms), 80.0, places=6)
    self.assertAlmostEqual(_kph(cluster_ms), 80.0, places=6)

    # Integer rounding at a crawl must not train the ratio (5/9 → 0.56, or clamped 0.85).
    self.assertLess(9.0 * KPH, CLUSTER_RATIO_MIN_SPEED_MS)
    _settle(80.0, KPH, 5.0 * KPH, 9.0 * KPH, ratio=ratio, frames=500)
    self.assertEqual(ratio.ratio, 1.0)

    trained, _, ratio = _settle(80.0, KPH, 78.0 * KPH, 80.5 * KPH, ratio=ratio)
    held = ratio.ratio
    speed_ms, _, _ = _settle(80.0, KPH, 4.0 * KPH, 8.0 * KPH, ratio=ratio, frames=500)
    self.assertEqual(ratio.ratio, held)
    self.assertAlmostEqual(speed_ms, trained, places=6)
    # Stopped, with a learned ratio: keep the corrected target so a resume does not jump back up.
    speed_ms, cluster_ms, _ = _settle(80.0, KPH, 0.0, 0.0, ratio=ratio, frames=100)
    self.assertEqual(ratio.ratio, held)
    self.assertAlmostEqual(_kph(cluster_ms), 80.0, places=6)
    self.assertAlmostEqual(_kph(speed_ms), 80.0 * 78.0 / 80.5, delta=0.02)

  def test_sna_does_not_move_ratio(self):
    _, _, ratio = _settle(80.0, KPH, 80.0 * KPH, 82.0 * KPH)
    held = ratio.ratio
    sna_vehicle = (DI_VEHICLE_SPEED_MAX_KPH + 2.6) * KPH  # 287.6 kph
    speed_ms, cluster_ms, _ = _settle(80.0, KPH, sna_vehicle, 82.0 * KPH, ratio=ratio, frames=400)
    self.assertEqual(ratio.ratio, held)
    self.assertAlmostEqual(_kph(cluster_ms), 80.0, places=6)
    self.assertAlmostEqual(speed_ms, 80.0 * held * KPH, places=6)

    _settle(80.0, KPH, 80.0 * KPH, None, ratio=ratio, frames=400)
    self.assertEqual(ratio.ratio, held)
    self.assertIsNone(ui_speed_ms(DI_UI_SPEED_SNA, KPH))

  def test_ratio_is_clamped_and_smooth(self):
    # 50/100 would be 0.5. Clamp keeps the target at 85% of the set speed, not 50%.
    speed_ms, cluster_ms, ratio = _settle(80.0, KPH, 50.0 * KPH, 100.0 * KPH)
    self.assertAlmostEqual(ratio.ratio, CLUSTER_TRUE_RATIO_MIN, delta=1e-4)
    self.assertAlmostEqual(_kph(speed_ms), 80.0 * CLUSTER_TRUE_RATIO_MIN, delta=0.02)
    self.assertAlmostEqual(_kph(cluster_ms), 80.0, places=6)

    # Displayed speed below true speed must not raise the longitudinal target.
    speed_ms, _, ratio = _settle(80.0, KPH, 90.0 * KPH, 80.0 * KPH)
    self.assertAlmostEqual(ratio.ratio, CLUSTER_TRUE_RATIO_MAX, places=6)
    self.assertAlmostEqual(_kph(speed_ms), 80.0, delta=0.02)

    fresh = ClusterSpeedRatio()
    speed_ms, _ = update_cruise_speeds(80.0, KPH, 78.0 * KPH, 80.5 * KPH, fresh, True)
    # One 100 Hz sample slews the target by a fraction of a km/h, not straight to ~77.6.
    self.assertGreater(_kph(speed_ms), 79.9)
    self.assertLess(abs(_kph(speed_ms) - 80.0), 0.2)
    self.assertGreater(fresh.ratio, CLUSTER_TRUE_RATIO_MIN)

  def test_unknown_units_leave_speed_unset(self):
    ratio = ClusterSpeedRatio()
    speed_ms, cluster_ms = update_cruise_speeds(80.0, None, 20.0, 21.0, ratio, True)
    self.assertEqual((speed_ms, cluster_ms), (0.0, 0.0))
    self.assertEqual(ratio.ratio, 1.0)
    speed_ms, cluster_ms = update_cruise_speeds(float("nan"), KPH, 20.0, 21.0, ratio, True)
    self.assertEqual((speed_ms, cluster_ms), (0.0, 0.0))


class TestDisplayedSpeedSettles(unittest.TestCase):
  def test_screen_settles_on_set_speed(self):
    # Closed loop: DI_uiSpeed = round(scale * DI_vehicleSpeed), cruise law tracks the scaled target.
    for set_kph, scale in ((80.0, 80.5 / 78.0), (80.0, 82.0 / 80.0), (78.0, 82.0 / 80.0)):
      v_kph, ui_final = _drive(set_kph, scale)
      self.assertTrue(all(ui == set_kph for ui in ui_final), f"set {set_kph} scale {scale:.4f} ui {ui_final[-5:]} v {v_kph:.2f}")
      self.assertAlmostEqual(v_kph, set_kph / scale, delta=1.5)

  def test_low_speed_noise_then_cruise_still_settles(self):
    v_kph, ui_final = _drive(80.0, 82.0 / 80.0, low_speed_noise_s=20.0)
    self.assertTrue(all(ui == 80 for ui in ui_final), ui_final[-5:])
    self.assertAlmostEqual(v_kph, 80.0 * 80.0 / 82.0, delta=1.5)


def _drive(set_kph: float, scale: float, seconds: float = 90.0, low_speed_noise_s: float = 0.0) -> tuple[float, list[int]]:
  """Point-mass car. a = clip(v_cruise - v, -0.5, 2), matching get_cruise_accel's P gain."""
  ratio = ClusterSpeedRatio()
  v = 0.0
  dt = 0.01
  steps = int(seconds / dt)
  ui_final: list[int] = []
  for i in range(steps):
    t = i * dt
    v_kph = v / KPH
    if t < low_speed_noise_s and v < CLUSTER_RATIO_MIN_SPEED_MS:
      ui = 3 if int(t) % 2 == 0 else 9  # integer flicker that would imply a wild ratio
    else:
      ui = int(math.floor(v_kph * scale + 0.5))
    ui = min(max(ui, 0), DI_UI_SPEED_SNA - 1)
    speed_ms, _ = update_cruise_speeds(set_kph, KPH, v, ui * KPH, ratio, True)
    accel = min(max(speed_ms - v, -0.5), 2.0)
    v = max(0.0, v + accel * dt)
    if i >= steps - 500:
      ui_final.append(int(math.floor((v / KPH) * scale + 0.5)))
  return v / KPH, ui_final


if __name__ == "__main__":
  unittest.main()
