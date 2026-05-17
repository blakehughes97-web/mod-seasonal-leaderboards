-- === SEASONAL LEADERBOARDS - Tables for seasons and scores ===

CREATE TABLE IF NOT EXISTS `seasonal_leaderboard_seasons` (
  `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
  `name` VARCHAR(128) NOT NULL,
  `start_time` INT UNSIGNED NOT NULL,
  `end_time` INT UNSIGNED NOT NULL,
  `is_active` TINYINT(1) NOT NULL DEFAULT 1,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS `seasonal_leaderboard_scores` (
  `season_id` INT UNSIGNED NOT NULL,
  `player_guid` INT UNSIGNED NOT NULL,
  `category` VARCHAR(32) NOT NULL,
  `score` INT UNSIGNED NOT NULL DEFAULT 0,
  PRIMARY KEY (`season_id`,`player_guid`,`category`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Example first season (90 days)
INSERT IGNORE INTO `seasonal_leaderboard_seasons` (`name`, `start_time`, `end_time`, `is_active`) 
VALUES ('Season 1', UNIX_TIMESTAMP(), UNIX_TIMESTAMP() + 7776000, 1);