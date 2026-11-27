-- GameDB Initial Schema
-- Baseline schema for future migration scripts.
-- MySQL 8.x

CREATE DATABASE IF NOT EXISTS `mydb`
    DEFAULT CHARACTER SET utf8mb4;

USE `mydb`;

-- ============================================================
-- account
-- ============================================================

CREATE TABLE IF NOT EXISTS `account`
(
    `account_id` INT NOT NULL,
    `nickname`   VARCHAR(45) NOT NULL,
    `level`      INT NOT NULL,
    `exp`        INT NOT NULL,

    PRIMARY KEY (`account_id`),
    UNIQUE KEY `nickname_UNIQUE` (`nickname`)
)
ENGINE=InnoDB
DEFAULT CHARSET=utf8mb4;


-- ============================================================
-- friend
-- ============================================================

CREATE TABLE IF NOT EXISTS `friend`
(
    `account_id`        INT NOT NULL,
    `friend_account_id` INT NOT NULL,

    PRIMARY KEY (`account_id`),
    UNIQUE KEY `friend_account_id_UNIQUE` (`friend_account_id`)
)
ENGINE=InnoDB
DEFAULT CHARSET=utf8mb4;
