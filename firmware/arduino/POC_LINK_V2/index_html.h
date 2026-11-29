#ifndef INDEX_HTML_H
#define INDEX_HTML_H

#include <pgmspace.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>

<html lang="th">

<head>

  <meta charset="UTF-8">

  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">

  <title>KCLINK RSC-1 - Remote Station Control</title>

  <style>

    /* ========================================================================

       100% PURE OFFLINE CSS - ZERO EXTERNAL DEPENDENCIES

       ======================================================================== */

    *, *::before, *::after {

      box-sizing: border-box;

      margin: 0;

      padding: 0;

    }



    body {

      background-color: #080c14;

      color: #f1f5f9;

      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, "Helvetica Neue", Arial, sans-serif;

      min-height: 100vh;

      display: flex;

      flex-direction: column;

      justify-content: space-between;

      padding: 10px;

      user-select: none;

      -webkit-user-select: none;

      touch-action: manipulation;

    }



    .container {

      width: 100%;

      max-width: 580px;

      margin: 0 auto;

      display: flex;

      flex-direction: column;

      gap: 10px;

    }



    /* ========================================================================

       RESPONSIVE & ANDROID APK SCREEN ADAPTATION

       (Web page maintains exact current 580px centered layout;

        Android APK expands dynamically to fill 100% of device screen width)

       ======================================================================== */

    body.is-android-apk {

      padding: 6px 6px 12px 6px !important;

      width: 100% !important;

      min-width: 100% !important;

      box-sizing: border-box !important;

      overflow-x: hidden !important;

    }



    body.is-android-apk .container {

      width: 100% !important;

      max-width: 100% !important;

      margin: 0 auto !important;

      padding: 0 !important;

      gap: 8px !important;

      box-sizing: border-box !important;

    }



    body.is-android-apk .top-bar {

      border-radius: 12px;

      padding: 8px 10px;

    }



    body.is-android-apk .user-strip {

      border-radius: 10px;

      padding: 6px 10px;

    }



    body.is-android-apk .radio-bezel-classic {

      border-radius: 14px;

      padding: 10px 8px;

    }



    body.is-android-apk .ptt-panel {

      border-radius: 14px;

      padding: 10px 8px;

      gap: 8px;

    }



    body.is-android-apk .btn-ptt {

      border-radius: 12px;

      padding: 16px 10px;

    }



    body.is-android-apk .user-list-card {

      border-radius: 14px;

      padding: 10px 12px;

    }



    body.is-android-apk .user-chip {

      padding: 8px 14px;

    }



    body.is-android-apk .user-chip-name {

      font-size: 13.5px;

    }



    body.is-android-apk .user-chip-status {

      font-size: 12.5px;

    }



    body.is-android-apk .freq-large {

      font-size: clamp(36px, 11vw, 48px);

    }



    body.is-android-apk .freq-mhz,

    body.is-android-apk .freq-khz {

      font-size: clamp(26px, 8vw, 36px);

    }



    /* ========================================================================

       COMPACT POC RADIO SCREEN ADAPTATION (QVGA 240x320, 320x240 & SMALL SCREENS)

       Auto-activates when screen width <= 360px or height <= 480px, or via .is-poc-compact class.

       Provides zero-scroll, high-density layout designed for handheld POC radios.

       ======================================================================== */

    @media (max-width: 360px), (max-height: 480px) {

      html, body {

        padding: 2px 4px 6px 4px !important;

        font-size: 13px !important;

      }

      .container {

        gap: 3px !important;

        max-width: 100% !important;

      }

      .top-bar {

        padding: 4px 6px !important;

        border-radius: 8px !important;

      }

      .brand-group {

        gap: 5px !important;

      }

      .brand-badge-icom {

        width: 34px !important;

        height: 34px !important;

        border-radius:  7px !important;

      }

      .brand-badge-icom svg,

      .icom-logo-svg {

        width: 26px !important;

        height: auto !important;

        max-height: 20px !important;

      }

      .brand-title {

        font-size: 11px !important;

        letter-spacing: 0px !important;

      }

      .brand-sub {

        display: none !important;

      }

      .header-clock {

        font-size: 11px !important;

      }

      .conn-badge {

        font-size: 8px !important;

        padding: 1px 4px !important;

      }

      .header-gear-btn {

        width: 24px !important;

        height: 24px !important;

        font-size: 12px !important;

        border-radius: 6px !important;

      }

      .user-strip {

        padding: 3px 6px !important;

        border-radius: 8px !important;

      }

      .user-avatar-icon {

        width: 20px !important;

        height: 20px !important;

        font-size: 10px !important;

      }

      .user-status-text {

        font-size: 10px !important;

      }

      .header-link-pill {

        font-size: 8.5px !important;

        padding: 1.5px 7px !important;

        max-width: none !important;

        border-radius: 8px !important;

        margin-top: 1px !important;

      }

      .user-actions {

        gap: 4px !important;

      }

      .btn-auth-action {

        padding: 3px 8px !important;

        font-size: 9.5px !important;

        border-radius: 6px !important;

      }

      .radio-bezel-classic {

        padding: 4px 5px !important;

        border-radius: 8px !important;

      }

      .bezel-top-classic {

        margin-bottom: 2px !important;

      }

      .transceiver-title-pill {

        font-size: 8px !important;

        padding: 1px 4px !important;

      }

      .theme-btn-classic {

        font-size: 8px !important;

        padding: 1px 5px !important;

      }

      .radio-display-classic {

        padding: 4px 6px !important;

        border-radius: 6px !important;

      }

      .classic-indicator-bar {

        font-size: 7.5px !important;

        margin-bottom: 1px !important;

      }

      .indicator-tag-classic {

        font-size: 7px !important;

        padding: 0.5px 3px !important;

      }

      .classic-freq-row {

        margin: 1px 0 !important;

      }

      .classic-freq-val {

        font-size: 24px !important;

        letter-spacing: -0.5px !important;

        line-height: 1 !important;

      }

      .classic-freq-sub {

        font-size: 13px !important;

      }

      .classic-channel-box {

        font-size: 8px !important;

      }

      .classic-channel-title {

        font-size: 6.5px !important;

      }

      .classic-channel-num {

        font-size: 10px !important;

      }

      .classic-smeter-wrap {

        margin-top: 1px !important;

      }

      .classic-smeter-labels {

        font-size: 6.5px !important;

      }

      .classic-smeter-track {

        height: 5px !important;

      }

      .tune-btn-group {

        gap: 4px !important;

        margin-top: 2px !important;

      }

      .btn-tune {

        padding: 2.5px 5px !important;

        font-size: 9px !important;

        min-height: 24px !important;

      }

      .bezel-footer-classic {

        font-size: 7px !important;

        margin-top: 1px !important;

      }

      .radio-bezel-scope {

        padding: 4px !important;

        border-radius: 8px !important;

      }

      .scope-waterfall-box {

        height: 55px !important;

      }

      .scope-channel-name {

        font-size: 8px !important;

      }

      .scope-freq-main {

        font-size: 20px !important;

      }

      .ptt-panel {

        padding: 4px !important;

        border-radius: 8px !important;

        gap: 2px !important;

      }

      .btn-ptt {

        padding: 6px 4px !important;

        min-height: 38px !important;

        border-radius: 8px !important;

      }

      .ptt-main-label {

        font-size: 11.5px !important;

      }

      .ptt-sub-label {

        font-size: 8px !important;

      }

      .ptt-toggle-bar {

        padding: 1px 4px !important;

        font-size: 8px !important;

      }

      .btn-toggle-switch {

        padding: 1px 5px !important;

        font-size: 7.5px !important;

      }

      .user-list-card {

        padding: 3px 6px !important;

        border-radius: 8px !important;

      }

      .user-list-header {

        font-size: 8.5px !important;

      }

      .active-user-badge {

        font-size: 8px !important;

        padding: 1px 4px !important;

      }

      .modal-content {

        max-width: 96% !important;

        padding: 8px 6px !important;

        border-radius: 8px !important;

        max-height: 92vh !important;

      }

      .modal-title {

        font-size: 12px !important;

      }

      .settings-blue-group {

        background: transparent !important;

        border: none !important;

        padding: 0 !important;

        gap: 0 !important;

        margin-bottom: 0 !important;

      }

      .settings-group-header {

        padding: 6px 10px !important;

        margin-bottom: 0 !important;

      }

      .settings-group-title {

        font-size: 11px !important;

      }

      .form-input, .profile-select {

        font-size: 10px !important;

        padding: 3px 5px !important;

        height: 28px !important;

      }

    }



    /* Targetable via JS class .is-poc-compact */

    body.is-poc-compact {

      padding: 2px 4px 6px 4px !important;

      font-size: 13px !important;

    }

    body.is-poc-compact .container {

      gap: 3px !important;

      max-width: 100% !important;

    }

    body.is-poc-compact .top-bar {

      padding: 4px 6px !important;

      border-radius: 8px !important;

    }

    body.is-poc-compact .brand-group {

      gap: 5px !important;

    }

    body.is-poc-compact .brand-badge-icom {

      width: 34px !important;

      height: 34px !important;

      border-radius:  7px !important;

    }

    body.is-poc-compact .brand-badge-icom svg,

    body.is-poc-compact .icom-logo-svg {

      width: 26px !important;

      height: auto !important;

      max-height: 20px !important;

    }

    body.is-poc-compact .brand-title {

      font-size: 11px !important;

      letter-spacing: 0px !important;

    }

    body.is-poc-compact .brand-sub {

      display: none !important;

    }

    body.is-poc-compact .header-clock {

      font-size: 11px !important;

    }

    body.is-poc-compact .conn-badge {

      font-size: 8px !important;

      padding: 1px 4px !important;

    }

    body.is-poc-compact .header-gear-btn {

      width: 24px !important;

      height: 24px !important;

      font-size: 12px !important;

      border-radius: 6px !important;

    }

    body.is-poc-compact .user-strip {

      padding: 3px 6px !important;

      border-radius: 8px !important;

    }

    body.is-poc-compact .user-avatar-icon {

      width: 20px !important;

      height: 20px !important;

      font-size: 10px !important;

    }

    body.is-poc-compact .user-status-text {

      font-size: 10px !important;

    }

    body.is-poc-compact .header-link-pill {

      font-size: 8.5px !important;

      padding: 1.5px 7px !important;

      max-width: none !important;

      border-radius: 8px !important;

      margin-top: 1px !important;

    }

    body.is-poc-compact .user-actions {

      gap: 4px !important;

    }

    body.is-poc-compact .btn-auth-action {

      padding: 3px 8px !important;

      font-size: 9.5px !important;

      border-radius: 6px !important;

    }

    body.is-poc-compact .radio-bezel-classic {

      padding: 4px 5px !important;

      border-radius: 8px !important;

    }

    body.is-poc-compact .bezel-top-classic {

      margin-bottom: 2px !important;

    }

    body.is-poc-compact .transceiver-title-pill {

      font-size: 8px !important;

      padding: 1px 4px !important;

    }

    body.is-poc-compact .theme-btn-classic {

      font-size: 8px !important;

      padding: 1px 5px !important;

    }

    body.is-poc-compact .radio-display-classic {

      padding: 4px 6px !important;

      border-radius: 6px !important;

    }

    body.is-poc-compact .classic-indicator-bar {

      font-size: 7.5px !important;

      margin-bottom: 1px !important;

    }

    body.is-poc-compact .indicator-tag-classic {

      font-size: 7px !important;

      padding: 0.5px 3px !important;

    }

    body.is-poc-compact .classic-freq-row {

      margin: 1px 0 !important;

    }

    body.is-poc-compact .classic-freq-val {

      font-size: 24px !important;

      letter-spacing: -0.5px !important;

      line-height: 1 !important;

    }

    body.is-poc-compact .classic-freq-sub {

      font-size: 13px !important;

    }

    body.is-poc-compact .classic-channel-box {

      font-size: 8px !important;

    }

    body.is-poc-compact .classic-channel-title {

      font-size: 6.5px !important;

    }

    body.is-poc-compact .classic-channel-num {

      font-size: 10px !important;

    }

    body.is-poc-compact .classic-smeter-wrap {

      margin-top: 1px !important;

    }

    body.is-poc-compact .classic-smeter-labels {

      font-size: 6.5px !important;

    }

    body.is-poc-compact .classic-smeter-track {

      height: 5px !important;

    }

    body.is-poc-compact .tune-btn-group {

      gap: 4px !important;

      margin-top: 2px !important;

    }

    body.is-poc-compact .btn-tune {

      padding: 2.5px 5px !important;

      font-size: 9px !important;

      min-height: 24px !important;

    }

    body.is-poc-compact .bezel-footer-classic {

      font-size: 7px !important;

      margin-top: 1px !important;

    }

    body.is-poc-compact .radio-bezel-scope {

      padding: 4px !important;

      border-radius: 8px !important;

    }

    body.is-poc-compact .scope-waterfall-box {

      height: 55px !important;

    }

    body.is-poc-compact .scope-channel-name {

      font-size: 8px !important;

    }

    body.is-poc-compact .scope-freq-main {

      font-size: 20px !important;

    }

    body.is-poc-compact .ptt-panel {

      padding: 4px !important;

      border-radius: 8px !important;

      gap: 2px !important;

    }

    body.is-poc-compact .btn-ptt {

      padding: 6px 4px !important;

      min-height: 38px !important;

      border-radius: 8px !important;

    }

    body.is-poc-compact .ptt-main-label {

      font-size: 11.5px !important;

    }

    body.is-poc-compact .ptt-sub-label {

      font-size: 8px !important;

    }

    body.is-poc-compact .ptt-toggle-bar {

      padding: 1px 4px !important;

      font-size: 8px !important;

    }

    body.is-poc-compact .btn-toggle-switch {

      padding: 1px 5px !important;

      font-size: 7.5px !important;

    }

    body.is-poc-compact .user-list-card {

      padding: 3px 6px !important;

      border-radius: 8px !important;

    }

    body.is-poc-compact .user-list-header {

      font-size: 8.5px !important;

    }

    body.is-poc-compact .active-user-badge {

      font-size: 8px !important;

      padding: 1px 4px !important;

    }

    body.is-poc-compact .modal-content {

      max-width: 96% !important;

      padding: 8px 6px !important;

      border-radius: 8px !important;

      max-height: 92vh !important;

    }

    body.is-poc-compact .modal-title {

      font-size: 12px !important;

    }

    body.is-poc-compact .settings-blue-group {

      background: transparent !important;

      border: none !important;

      padding: 0 !important;

      gap: 0 !important;

      margin-bottom: 0 !important;

    }

    body.is-poc-compact .settings-group-header {

      padding: 6px 10px !important;

      margin-bottom: 0 !important;

    }

    body.is-poc-compact .settings-group-title {

      font-size: 11px !important;

    }

    body.is-poc-compact .form-input, body.is-poc-compact .profile-select {

      font-size: 10px !important;

      padding: 3px 5px !important;

      height: 28px !important;

    }



    /* ------------------------------------------------------------------------

       TOP BAR (ADAPTIVE BRANDING BASED ON THEME)

       ------------------------------------------------------------------------ */

    .top-bar {

      background: #0f172a;

      border: 1px solid #1e293b;

      border-radius: 16px;

      padding: 10px 14px;

      display: flex;

      align-items: center;

      justify-content: space-between;

      box-shadow: 0 4px 14px rgba(0,0,0,0.6);

    }



    .brand-group {

      display: flex;

      align-items: center;

      gap: 10px;

    }



    /* Header ICOM Brand Badge */

    .brand-badge-icom {
      width: 42px;
      height: 42px;
      background: transparent !important;
      border: none !important;
      border-radius: 10px;
      display: flex;
      align-items: center;
      justify-content: center;
      box-shadow: none !important;
      flex-shrink: 0;
      overflow: hidden;
    }
    .kclink-logo-img {
      width: 100% !important;
      height: 100% !important;
      max-width: none !important;
      max-height: none !important;
      object-fit: contain !important;
      display: block !important;
    }



    .brand-badge-icom svg,

    .icom-logo-svg {

      width: 34px !important;

      height: auto !important;

      max-height: 26px !important;

      display: block !important;

      color: #000 !important;

    }



    #brand-scope .brand-badge-icom {
      background: transparent !important;
      border: none !important;
      box-shadow: none !important;
    }

    #brand-scope .icom-logo-svg {

      color: #ffffff !important;

    }



    .brand-title-wrap {

      display: flex;

      flex-direction: column;

      justify-content: center;

    }

    .brand-title {

      font-size: 16px;

      font-weight: 800;

      color: #ffffff;

      line-height: 1.2;

      letter-spacing: 0.3px;

    }

    .brand-sub {

      font-size: 9.5px;

      color: #ffffff;

      font-weight: 400;

      letter-spacing: 0.6px;

      margin-top: 2px;

      line-height: 1.2;

    }



    /* Header Link Pill under KCLINK RSC-1 */

    .header-link-pill {

      display: inline-flex;

      align-items: center;

      gap: 4px;

      font-size: 10px;

      border-radius: 10px;

      padding: 1.5px 8px;

      font-weight: 600;

      cursor: pointer;

      max-width: none !important;

      white-space: nowrap;

      margin-top: 2px;

      transition: all 0.25s ease;

      line-height: 1.2;

    }



    /* ตอนที่ยังไม่เข้าสู่ระบบ (แสดงสีเทา) */

    .header-link-pill.offline,

    .header-link-pill:not(.online) {

      color: #94a3b8 !important;

      background: rgba(100, 116, 139, 0.2) !important;

      border: 1px solid rgba(148, 163, 184, 0.35) !important;

      box-shadow: none !important;

    }

    .header-link-pill.offline:hover,

    .header-link-pill:not(.online):hover {

      background: rgba(100, 116, 139, 0.35) !important;

      border-color: #cbd5e1 !important;

      color: #f1f5f9 !important;

    }



    /* ตอนที่เข้าสู่ระบบแล้ว (แสดงสีฟ้าสดใส) */

    .header-link-pill.online {

      color: #38bdf8 !important;

      background: rgba(14, 165, 233, 0.18) !important;

      border: 1px solid rgba(56, 189, 248, 0.5) !important;

      box-shadow: 0 0 8px rgba(56, 189, 248, 0.25) !important;

    }

    .header-link-pill.online:hover {

      background: rgba(14, 165, 233, 0.35) !important;

      border-color: #7dd3fc !important;

      color: #e0f2fe !important;

    }



    /* Header Right Block (Time + Online/Offline Status) */

    .header-right-group {

      display: flex;

      align-items: center;

      gap: 10px;

      margin-left: auto;

    }



    .header-status-col {

      display: flex;

      flex-direction: column;

      align-items: center;

      justify-content: center;

      gap: 3px;

    }



    .header-clock {

      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, monospace;

      font-size: 15px;

      font-weight: 800;

      color: #ffffff;

      letter-spacing: 0.5px;

      line-height: 1.1;

    }



    /* Status Badge */

    .conn-badge {

      font-size: 9.5px;

      font-weight: 800;

      letter-spacing: 0.8px;

      text-transform: uppercase;

      padding: 2px 7px;

      border-radius: 5px;

      line-height: 1.1;

      text-align: center;

      transition: all 0.2s ease;

      display: inline-block;

    }



    .conn-badge.online {

      background: rgba(16, 185, 129, 0.15);

      border: 1px solid #10b981;

      color: #10b981;

      box-shadow: 0 0 6px rgba(16, 185, 129, 0.25);

    }



    .conn-badge.offline {

      background: rgba(100, 116, 139, 0.15);

      border: 1px solid #64748b;

      color: #94a3b8;

      box-shadow: none;

    }



    /* Gear Button matching the height of Time + Badge */

    .header-gear-btn {

      width: 38px;

      height: 38px;

      background: #1e293b;

      border: 1px solid #334155;

      border-radius: 10px;

      color: #cbd5e1;

      display: flex;

      align-items: center;

      justify-content: center;

      cursor: pointer;

      transition: all 0.2s ease;

      box-shadow: 0 2px 6px rgba(0,0,0,0.4);

      flex-shrink: 0;

    }



    .header-gear-btn:hover {

      background: #334155;

      color: #38bdf8;

      border-color: #38bdf8;

      transform: scale(1.05);

    }



    .header-gear-btn:active {

      transform: scale(0.95);

    }



    /* Legacy compatibility styles */

    .btn-icon {

      background: #1e293b;

      border: 1px solid #334155;

      color: #cbd5e1;

      width: 32px;

      height: 32px;

      border-radius: 8px;

      display: flex;

      align-items: center;

      justify-content: center;

      cursor: pointer;

      transition: background 0.15s;

    }

    .conn-pill {

      display: flex;

      align-items: center;

      gap: 5px;

      padding: 4px 8px;

      border-radius: 12px;

      font-size: 10px;

      font-family: monospace;

      font-weight: 700;

      background: rgba(6, 78, 59, 0.7);

      border: 1px solid #10b981;

      color: #6ee7b7;

    }

    .pulse-dot {

      width: 7px;

      height: 7px;

      border-radius: 50%;

      background: #10b981;

      box-shadow: 0 0 6px #10b981;

    }



    /* ------------------------------------------------------------------------

       SECTION 2: USER LOGIN / LOGOUT & OPERATOR STATUS STRIP

       ------------------------------------------------------------------------ */

    .user-strip {

      background: #0f172a;

      border: 1px solid #1e293b;

      border-radius: 12px;

      padding: 7px 12px;

      display: flex;

      align-items: center;

      justify-content: space-between;

      min-height: 46px;

      box-sizing: border-box;

      transition: all 0.2s ease;

    }

    .user-strip.logged-in {

      border-color: rgba(16, 185, 129, 0.35);

      background: linear-gradient(90deg, rgba(6, 78, 59, 0.22), #0f172a);

    }

    .user-strip.talking {

      border-color: rgba(239, 68, 68, 0.45);

      background: linear-gradient(90deg, rgba(185, 28, 28, 0.22), #0f172a);

    }



    /* ด้านซ้าย: รูปคน + สถานะ OFFLINE / STANDBY / TALKING + นามเรียกขาน */

    .user-operator-status {

      display: flex;

      align-items: center;

      gap: 10px;

    }



    /* 1. รูปคน: สีเทาเมื่อยังไม่เข้าสู่ระบบ, สีเขียวเมื่อเข้าสู่ระบบแล้ว */

    .user-avatar-icon {

      width: 32px;

      height: 32px;

      border-radius: 50%;

      display: inline-flex;

      align-items: center;

      justify-content: center;

      flex-shrink: 0;

      transition: all 0.2s ease;

    }

    .user-avatar-icon.offline {

      background: #1e293b;

      color: #64748b;

      border: 1px solid #334155;

    }

    .user-avatar-icon.online {

      background: rgba(16, 185, 129, 0.18);

      color: #10b981;

      border: 1px solid #10b981;

      box-shadow: 0 0 8px rgba(16, 185, 129, 0.35);

    }

    .user-avatar-icon.talking {

      background: rgba(16, 185, 129, 0.25);

      color: #10b981;

      border: 1px solid #ef4444;

      box-shadow: 0 0 10px rgba(239, 68, 68, 0.6);

      animation: avatarPulse 0.8s infinite alternate;

    }

    @keyframes avatarPulse {

      0% { transform: scale(1); }

      100% { transform: scale(1.06); }

    }



    /* 2. ข้อความสถานะ: OFFLINE สีเทา, STANDBY สีเขียว, TALKING สีแดง */

    .user-status-info {

      display: flex;

      align-items: center;

      gap: 8px;

    }

    .user-status-text {

      font-size: 13px;

      font-weight: 800;

      letter-spacing: 0.5px;

      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;

    }

    .user-status-text.offline {

      color: #64748b;

    }

    .user-status-text.standby {

      color: #10b981;

      text-shadow: 0 0 8px rgba(16, 185, 129, 0.4);

    }

    .user-status-text.talking {

      color: #ef4444;

      text-shadow: 0 0 8px rgba(239, 68, 68, 0.5);

      animation: talkingBlink 0.8s infinite;

    }

    @keyframes talkingBlink {

      0%, 100% { opacity: 1; }

      50% { opacity: 0.4; }

    }



    .user-callsign-badge {

      display: none !important;

      font-size: 11px;

      font-weight: 800;

      font-family: monospace;

      color: #38bdf8;

      background: rgba(56, 189, 248, 0.12);

      border: 1px solid rgba(56, 189, 248, 0.35);

      padding: 2px 7px;

      border-radius: 6px;

      letter-spacing: 0.5px;

    }



    /* 3. ปุ่มด้านขวา: สีเทาเมื่อยังไม่เข้าสู่ระบบ, สีน้ำเงินขาวเดิมเมื่อเข้าสู่ระบบสำเร็จ */

    .user-actions {

      display: flex;

      align-items: center;

      gap: 6px;

    }

    .btn-auth-action {

      padding: 6px 14px;

      border-radius: 8px;

      font-size: 11px;

      font-weight: 800;

      cursor: pointer;

      display: flex;

      align-items: center;

      gap: 6px;

      transition: all 0.15s ease;

      white-space: nowrap;

    }

    .btn-auth-action:active {

      transform: scale(0.97);

    }



    /* เมื่อยังไม่เข้าสู่ระบบ: สีเทา */

    .btn-auth-gray {

      background: #1e293b;

      border: 1px solid #475569;

      color: #cbd5e1;

      box-shadow: 0 2px 4px rgba(0, 0, 0, 0.3);

    }

    .btn-auth-gray:hover {

      background: #334155;

      color: #ffffff;

      border-color: #64748b;

    }



    /* เมื่อเข้าสู่ระบบสำเร็จ: สีน้ำเงินขาวแบบเดิม */

    .btn-auth-blue {

      background: linear-gradient(180deg, #2563eb, #1d4ed8);

      border: 1px solid #3b82f6;

      color: #ffffff;

      box-shadow: 0 2px 6px rgba(37, 99, 235, 0.4);

    }

    .btn-auth-blue:hover {

      background: #3b82f6;

      box-shadow: 0 3px 8px rgba(59, 130, 246, 0.5);

    }



    /* ปุ่มปิดโปรแกรมออกจาก Android สมบูรณ์ (สีแดง) */

    .btn-auth-exit {

      background: linear-gradient(180deg, #dc2626, #b91c1c) !important;

      border: 1px solid #ef4444 !important;

      color: #ffffff !important;

      box-shadow: 0 2px 6px rgba(220, 38, 38, 0.4) !important;

    }

    .btn-auth-exit:hover {

      background: #ef4444 !important;

      box-shadow: 0 3px 8px rgba(239, 68, 68, 0.5) !important;

    }



    /* Accordion Settings Stack: รวมหัวข้อเมนูให้ชนกัน ไม่มีช่องว่าง */

    .settings-accordion-stack {

      display: flex;

      flex-direction: column;

      gap: 0 !important;

      width: 100%;

      border-radius: 9px;

      overflow: hidden;

      border: 1px solid #7dd3fc;

      box-shadow: 0 4px 18px rgba(0, 0, 0, 0.45);

      background: rgba(15, 23, 42, 0.95);

      box-sizing: border-box;

    }

    .settings-accordion-stack .settings-blue-group {

      background: transparent !important;

      border: none !important;

      padding: 0 !important;

      margin: 0 !important;

      box-shadow: none !important;

      display: flex;

      flex-direction: column;

      gap: 0 !important;

      box-sizing: border-box;

      width: 100%;

    }

    .settings-accordion-stack .settings-group-header {

      cursor: pointer;

      user-select: none;

      -webkit-tap-highlight-color: transparent;

      display: flex;

      justify-content: space-between;

      align-items: center;

      padding: 10px 14px !important;

      margin: 0 !important;

      background: linear-gradient(90deg, #0284c7 0%, #0ea5e9 55%, #38bdf8 100%) !important;

      border: none !important;

      border-left: 5px solid #bae6fd !important;

      border-bottom: 1px solid rgba(2, 44, 80, 0.5) !important;

      border-radius: 0 !important;

      box-shadow: none !important;

      transition: all 0.15s ease;

    }

    .settings-accordion-stack .settings-blue-group:not(:first-of-type) .settings-group-header {

      border-top: 1px solid rgba(186, 230, 253, 0.35) !important;

    }

    .settings-accordion-stack .settings-blue-group.settings-local-group .settings-group-header {
      background: linear-gradient(90deg, #059669 0%, #10b981 55%, #34d399 100%) !important;
      border-left: 5px solid #a7f3d0 !important;
      border-bottom: 1px solid rgba(6, 78, 59, 0.5) !important;
    }

    .settings-accordion-stack .settings-blue-group.settings-local-group:not(:first-of-type) .settings-group-header {
      border-top: 1px solid rgba(167, 243, 208, 0.4) !important;
    }

    .settings-accordion-stack .settings-group-header:active {

      filter: brightness(0.92);

    }

    .settings-group-arrow {

      font-size: 11px;

      color: #ffffff;

      font-weight: 900;

      transition: transform 0.22s ease;

      display: inline-block;

      text-shadow: 0 1px 3px rgba(0, 0, 0, 0.6);

      margin-left: 6px;

    }

    .settings-blue-group.open .settings-group-arrow {

      transform: rotate(90deg);

    }

    .settings-accordion-stack .settings-group-body {

      display: none;

      background: rgba(15, 23, 42, 0.96);

      border: none !important;

      border-bottom: 1px solid rgba(56, 189, 248, 0.4) !important;

      border-radius: 0 !important;

      padding: 12px;

      margin: 0 !important;

      flex-direction: column;

      gap: 10px;

      box-sizing: border-box;

      box-shadow: inset 0 2px 8px rgba(0, 0, 0, 0.4);

      animation: fadeInGroup 0.2s ease-out;

    }

    .settings-accordion-stack .settings-blue-group.open .settings-group-body {

      display: flex;

    }

    @keyframes fadeInGroup {

      from { opacity: 0; transform: translateY(-4px); }

      to { opacity: 1; transform: translateY(0); }

    }

    .settings-group-title {

      color: #ffffff;

      font-size: 13px;

      font-weight: 800;

      letter-spacing: 0.4px;

      display: flex;

      align-items: center;

      gap: 7px;

      margin: 0;

      white-space: nowrap;

      text-shadow: 0 1px 3px rgba(2, 44, 80, 0.9);

    }

    .settings-group-badge {

      font-size: 10px;

      color: #10b981;

      background: rgba(16, 185, 129, 0.15);

      border: 1px solid rgba(16, 185, 129, 0.3);

      padding: 1px 7px;

      border-radius: 10px;

      font-weight: 600;

    }

    .mem-btn-arrow {

      width: 24px;

      height: 14px;

      padding: 0;

      display: flex;

      align-items: center;

      justify-content: center;

      font-size: 8px;

      font-weight: 900;

      color: #38bdf8;

      background: rgba(30, 41, 59, 0.95);

      border: 1px solid rgba(56, 189, 248, 0.45);

      border-radius: 3px;

      cursor: pointer;

      user-select: none;

      -webkit-tap-highlight-color: transparent;

      transition: all 0.1s ease;

    }

    .mem-btn-arrow:hover:not(:disabled) {

      background: #0284c7;

      color: #ffffff;

      border-color: #38bdf8;

    }

    .mem-btn-arrow:active:not(:disabled) {

      background: #0369a1;

      transform: scale(0.92);

    }

    .mem-btn-arrow:disabled {

      opacity: 0.18;

      cursor: not-allowed;

      border-color: #334155;

      color: #64748b;

    }

    .mem-ch-row {

      display: flex;

      gap: 6px;

      align-items: center;

      background: rgba(15, 23, 42, 0.85);

      padding: 4px 6px;

      border-radius: 6px;

      border: 1px solid #1e293b;

      box-sizing: border-box;

      transition: background 0.18s ease, border-color 0.18s ease, box-shadow 0.18s ease;

      cursor: pointer;

    }

    .mem-ch-row.highlight-row {

      background: linear-gradient(90deg, rgba(2, 132, 199, 0.32) 0%, rgba(14, 165, 233, 0.22) 100%) !important;

      border: 1.5px solid #38bdf8 !important;

      box-shadow: 0 0 12px rgba(56, 189, 248, 0.45), inset 0 0 8px rgba(56, 189, 248, 0.18) !important;

    }

    .mem-ch-row.highlight-row .mem-ch-num {

      border-color: #38bdf8 !important;

      background: rgba(2, 132, 199, 0.25) !important;

      color: #ffffff !important;

      text-shadow: 0 0 6px #38bdf8;

    }

    .mem-ch-row.highlight-row .mem-btn-arrow:not(:disabled) {

      border-color: #38bdf8;

      background: #0284c7;

      color: #ffffff;

    }

    .profile-select-wrap {

      background: rgba(15, 23, 42, 0.7);

      border: 1px solid rgba(56, 189, 248, 0.25);

      border-radius: 10px;

      padding: 10px;

      margin-bottom: 10px;

    }

    .profile-btn-add {

      background: linear-gradient(135deg, #10b981, #059669);

      color: #fff;

      border: none;

      border-radius: 6px;

      padding: 6px 10px;

      font-size: 11px;

      font-weight: 700;

      cursor: pointer;

      transition: all 0.2s ease;

    }

    .profile-btn-add:hover {

      filter: brightness(1.15);

      transform: translateY(-1px);

    }

    .profile-btn-del {

      background: rgba(239, 68, 68, 0.15);

      color: #ef4444;

      border: 1px solid rgba(239, 68, 68, 0.35);

      border-radius: 6px;

      padding: 6px 9px;

      font-size: 11px;

      cursor: pointer;

      transition: all 0.2s ease;

    }

    .profile-btn-del:hover:not(:disabled) {

      background: #ef4444;

      color: #fff;

    }



    /* ------------------------------------------------------------------------

       SECTIONS 3, 4, 5: MAIN RADIO CONTROLS & TELEMETRY

       (Dimmed & non-interactive when offline, normal when logged in)

       ------------------------------------------------------------------------ */

    .radio-main-controls {

      display: flex;

      flex-direction: column;

      gap: 10px;

      transition: opacity 0.25s ease, filter 0.25s ease;

    }

    .radio-main-controls.locked {

      opacity: 0.75;

      filter: grayscale(100%) brightness(1.12);

      pointer-events: none;

      user-select: none;

      cursor: not-allowed;

    }



    /* Hidden legacy compatibility styles */

    .btn-mic-action { display: none; }

    .toast-banner {

      position: fixed;

      bottom: 20px;

      left: 50%;

      transform: translateX(-50%);

      background: #0f172a;

      border: 1px solid #38bdf8;

      color: #f1f5f9;

      padding: 10px 18px;

      border-radius: 12px;

      font-size: 12px;

      line-height: 1.4;

      box-shadow: 0 8px 24px rgba(0,0,0,0.85);

      z-index: 9999;

      display: none;

      max-width: 90%;

      text-align: center;

    }



    /* ========================================================================

       THEME 1: ICOM IC-2300H CLASSIC LCD VIEWPORT

       ======================================================================== */

    .radio-bezel-classic {

      background: linear-gradient(180deg, #1c1917, #0c0a09);

      border: 3px solid #292524;

      border-radius: 20px;

      padding: 12px;

      box-shadow: 0 10px 25px rgba(0,0,0,0.8);

    }

    .bezel-header {

      display: flex;

      justify-content: space-between;

      align-items: center;

      margin-bottom: 8px;

    }

    .bezel-model {

      font-size: 10px;

      font-family: monospace;

      color: #cbd5e1;

      background: #000;

      padding: 2px 7px;

      border-radius: 4px;

      border: 1px solid #44403c;

      font-weight: 800;

      letter-spacing: 0.5px;

    }

    .bezel-header-right {

      display: flex;

      align-items: center;

      gap: 8px;

    }

    .color-picker-circles {

      display: flex;

      align-items: center;

      gap: 6px;

    }

    .btn-color {

      width: 15px;

      height: 15px;

      border-radius: 50%;

      border: 1.5px solid #ffffff;

      cursor: pointer;

      box-shadow: 0 2px 4px rgba(0,0,0,0.5);

      transition: transform 0.15s ease, box-shadow 0.15s ease;

    }

    .btn-color:hover {

      transform: scale(1.15);

      box-shadow: 0 0 6px rgba(255,255,255,0.7);

    }

    .btn-color:active {

      transform: scale(0.95);

    }

    .btn-color.active {

      box-shadow: 0 0 0 2px #ffffff, 0 0 8px rgba(255,255,255,0.9);

      transform: scale(1.15);

    }

    .btn-theme-toggle {

      background: linear-gradient(180deg, #1e293b, #0f172a);

      border: 1px solid #38bdf8;

      color: #38bdf8;

      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, monospace;

      font-size: 10.5px;

      font-weight: 800;

      padding: 3px 9px;

      border-radius: 6px;

      cursor: pointer;

      letter-spacing: 0.6px;

      transition: all 0.15s ease;

      box-shadow: 0 2px 5px rgba(0,0,0,0.4);

      display: inline-flex;

      align-items: center;

      justify-content: center;

      outline: none;

    }

    .btn-theme-toggle:hover {

      background: #0284c7;

      color: #ffffff;

      border-color: #38bdf8;

      box-shadow: 0 0 10px rgba(56, 189, 248, 0.5);

    }

    .btn-theme-toggle:active {

      transform: scale(0.95);

    }

    .btn-theme-toggle.theme-2-active {

      background: linear-gradient(180deg, #0284c7, #0369a1);

      border-color: #38bdf8;

      color: #ffffff;

      box-shadow: 0 0 8px rgba(56, 189, 248, 0.4);

    }



    /* LCD Screen */

    .lcd-screen {

      border-radius: 12px;

      padding: 10px 12px;

      border: 3px solid #1c1917;

      box-shadow: inset 0 0 20px rgba(0,0,0,0.5);

      position: relative;

      overflow: hidden;

      display: flex;

      flex-direction: column;

      justify-content: space-between;

      min-height: 148px;

      transition: background 0.3s;

    }

    .lcd-screen.amber {

      background: radial-gradient(ellipse at 50% 30%, #fbbf24 0%, #f59e0b 60%, #d97706 100%);

    }

    .lcd-screen.green {

      background: radial-gradient(ellipse at 50% 30%, #86efac 0%, #4ade80 60%, #22c55e 100%);

    }

    .lcd-screen.blue {

      background: radial-gradient(ellipse at 50% 30%, #7dd3fc 0%, #38bdf8 45%, #0284c7 80%, #0369a1 100%);

    }

    .lcd-screen.red {

      background: radial-gradient(ellipse at 50% 30%, #fca5a5 0%, #ef4444 45%, #dc2626 75%, #991b1b 100%);

    }



    .lcd-top-row {

      display: flex;

      justify-content: space-between;

      align-items: center;

      font-size: 10px;

      font-weight: 900;

      color: #0c0a09;

    }

    .lcd-badges { display: flex; align-items: center; gap: 5px; }

    .lcd-tag {

      padding: 1px 4px;

      border-radius: 2px;

      font-size: 9px;

      font-weight: 900;

      background: #000;

      color: #f59e0b;

      opacity: 0.12;

      transition: opacity 0.15s;

    }

    .lcd-tag.active { opacity: 1; }

    .lcd-screen.green .lcd-tag.active { color: #22c55e; }

    .lcd-screen.blue .lcd-tag.active { color: #38bdf8; }

    .lcd-screen.red .lcd-tag.active { color: #f87171; }

    .lcd-mem-badge {
      display: inline-block;
      padding: 1px 4px;
      border-radius: 2px;
      font-size: 11px;
      font-weight: 900;
      background: #000;
      color: #f59e0b;
      line-height: 1.1;
      margin-right: 8px;
      vertical-align: middle;
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, monospace;
    }
    .lcd-screen.green .lcd-mem-badge { color: #22c55e; }
    .lcd-screen.blue .lcd-mem-badge { color: #38bdf8; }
    .lcd-screen.red .lcd-mem-badge { color: #f87171; }



    .lcd-tag-busy {

      background: #064e3b;

      color: #34d399;

      cursor: pointer;

    }

    .lcd-tag-busy.active {

      background: #10b981;

      color: #000;

      opacity: 1;

      box-shadow: 0 0 6px rgba(16, 185, 129, 0.8);

    }

    .lcd-tag-tx {

      background: #7f1d1d;

      color: #fca5a5;

    }

    .lcd-tag-tx.active {

      background: #dc2626;

      color: #fff;

      opacity: 1;

      box-shadow: 0 0 8px rgba(220, 38, 38, 0.9);

    }



    .lcd-freq-row {

      display: flex;

      justify-content: space-between;

      align-items: baseline;

      margin: 4px 0;

    }

    .freq-large {

      font-size: 46px;

      font-weight: 900;

      font-family: "Courier New", Courier, monospace;

      color: #0c0a09;

      letter-spacing: -2px;

      line-height: 1;

    }

    .freq-small {

      font-size: 16px;

      font-weight: 900;

      font-family: monospace;

      color: #0c0a09;

      margin-left: 2px;

    }

    .freq-meta {

      text-align: right;

      font-family: monospace;

      font-weight: 700;

      color: #1c1917;

    }

    .ocr-tag { display: none; }

    .signal-text { font-size: 21px; font-weight: 900; letter-spacing: -0.5px; }



    /* S/RF METER */

    .meter-section {

      border-top: 2px solid rgba(0,0,0,0.25);

      padding-top: 4px;

    }

    .scale-labels {

      display: flex;

      justify-content: space-between;

      font-size: 9px;

      font-family: monospace;

      font-weight: 900;

      color: #0c0a09;

      margin-bottom: 2px;

    }

    .scale-ticks {

      display: flex;

      flex: 1;

      justify-content: space-between;

      padding: 0 4px;

    }

    .bars-container {

      display: flex;

      gap: 3px;

      background: rgba(0,0,0,0.15);

      padding: 3px;

      border-radius: 4px;

    }

    .meter-bar {

      flex: 1;

      height: 12px;

      background: #0c0a09;

      border-radius: 1px;

      opacity: 0.10;

      transition: opacity 0.1s;

    }

    .meter-bar.active { opacity: 0.95; }



    /* RJ45 Tuning UP/DN Buttons & On-Demand Real Camera Screen Button */

    .tuning-controls {

      display: grid;

      grid-template-columns: 1fr 1.15fr 1fr;

      gap: 6px;

      margin-top: 10px;

    }

    .btn-tune {

      background: linear-gradient(180deg, #27272a, #18181b);

      border: 1px solid #3f3f46;

      color: #f4f4f5;

      padding: 9px 8px;

      border-radius: 10px;

      font-size: 12.5px;

      font-weight: 800;

      display: flex;

      align-items: center;

      justify-content: center;

      gap: 5px;

      cursor: pointer;

      box-shadow: 0 2px 6px rgba(0,0,0,0.4);

      transition: all 0.12s;

      white-space: nowrap;

    }

    .btn-tune:active, .btn-tune.pulsing {

      background: #f59e0b;

      color: #000;

      transform: scale(0.97);

    }

    .btn-tune.tune-cooling {

      opacity: 0.65;

      cursor: wait !important;

      pointer-events: none !important;

    }

    .btn-tune .tune-sub {

      font-size: 9px;

      font-weight: normal;

      opacity: 0.7;

      font-family: monospace;

    }

    /* ปุ่ม "แสดงจอจริง" (On-Demand Real Camera View + Power Control) */

    .btn-real-screen {

      background: linear-gradient(180deg, #064e3b, #022c22);

      border: 1px solid #10b981;

      color: #6ee7b7;

      box-shadow: 0 2px 8px rgba(16, 185, 129, 0.25);

    }

    .btn-real-screen:hover {

      background: linear-gradient(180deg, #047857, #064e3b);

      color: #ffffff;

    }

    .btn-real-screen.active {

      background: linear-gradient(180deg, #16a34a, #15803d) !important;

      border-color: #4ade80 !important;

      color: #ffffff !important;

      box-shadow: 0 0 14px rgba(34, 197, 94, 0.65), inset 0 0 8px rgba(255,255,255,0.2) !important;

    }



    /* กรอบแสดงภาพหน้าจอจริงจากกล้อง (Real Camera Locked ROI Panel) */

    .real-cam-box {

      background: #05080f;

      border: 2px solid #22c55e;

      border-radius: 12px;

      padding: 6px;

      box-shadow: inset 0 0 20px rgba(0,0,0,0.85), 0 0 14px rgba(34, 197, 94, 0.2);

      display: flex;

      flex-direction: column;

      gap: 5px;

      min-height: 148px;

      position: relative;

    }

    .real-cam-top-bar {

      display: flex;

      justify-content: space-between;

      align-items: center;

      background: #09131c;

      border: 1px solid rgba(34, 197, 94, 0.3);

      border-radius: 6px;

      padding: 3px 7px;

      font-size: 9.5px;

      font-family: monospace;

      color: #86efac;

      flex-wrap: wrap;

      gap: 4px;

    }

    .real-cam-badge-live {

      display: inline-flex;

      align-items: center;

      gap: 5px;

      font-weight: 800;

      color: #4ade80;

    }

    .real-cam-dot {

      width: 7px;

      height: 7px;

      border-radius: 50%;

      background: #22c55e;

      box-shadow: 0 0 6px #22c55e;

      animation: pulse 1.2s infinite;

    }

    .real-cam-actions {

      display: flex;

      align-items: center;

      gap: 5px;

    }

    .btn-real-cam-mini {

      background: #1e293b;

      border: 1px solid #38bdf8;

      color: #bae6fd;

      font-size: 9px;

      font-weight: 700;

      padding: 2px 6px;

      border-radius: 4px;

      cursor: pointer;

    }

    .btn-real-cam-mini.locked {

      background: #14532d;

      border-color: #22c55e;

      color: #86efac;

    }

    .real-cam-viewport {

      position: relative;

      width: 100%;

      background: #000;

      border: 1.5px solid #1e293b;

      border-radius: 8px;

      overflow: hidden;

      display: flex;

      align-items: center;

      justify-content: center;

      min-height: 118px;

    }

    #real-screen-canvas {

      width: 100%;

      height: auto;

      aspect-ratio: 800 / 230;

      display: block;

      border-radius: 6px;

    }

    #real-cam-calib-wrap {

      position: relative;

      width: 100%;

      display: none;

    }

    #real-cam-raw-img {

      width: 100%;

      height: auto;

      max-height: 240px;

      object-fit: contain;

      display: block;

    }

    #real-cam-roi-canvas {

      position: absolute;

      top: 0;

      left: 0;

      width: 100%;

      height: 100%;

      cursor: crosshair;

      touch-action: none;

      z-index: 5;

    }

    .real-cam-status-overlay {

      position: absolute;

      inset: 0;

      background: rgba(5, 8, 15, 0.86);

      display: flex;

      flex-direction: column;

      align-items: center;

      justify-content: center;

      gap: 6px;

      color: #94a3b8;

      font-size: 11px;

      text-align: center;

      padding: 10px;

      z-index: 4;

    }



    .telemetry-row {

      margin-top: 8px;

      display: flex;

      justify-content: space-between;

      font-size: 10px;

      color: #71717a;

      font-family: monospace;

      padding: 0 4px;

    }



    /* ========================================================================

       THEME 2: ICOM IC-9700 SPECTRUM & WATERFALL SCOPE VIEWPORT

       ======================================================================== */

    .radio-bezel-scope {

      background: linear-gradient(180deg, #181b22, #0d0f14);

      border: 2px solid #232833;

      border-radius: 14px;

      padding: 8px;

      box-shadow: 0 10px 30px rgba(0,0,0,0.85);

    }

    .scope-rig-header {

      display: flex;

      justify-content: space-between;

      align-items: center;

      padding: 2px 4px 6px;

    }

    .scope-brand-label {

      font-family: -apple-system, BlinkMacSystemFont, "Impact", sans-serif;

      font-size: 14px;

      font-weight: 900;

      color: #ffffff;

      letter-spacing: 0.5px;

    }

    .scope-model-sub {

      font-family: monospace;

      font-size: 9px;

      font-weight: 800;

      color: #94a3b8;

      background: #000;

      padding: 1px 6px;

      border-radius: 4px;

      border: 1px solid #334155;

    }



    .ic-screen {

      background: #000000;

      border: 2px solid #11141c;

      border-radius: 8px;

      padding: 6px;

      box-shadow: inset 0 0 25px rgba(0,0,0,0.9);

      display: flex;

      flex-direction: column;

      gap: 4px;

    }



    .band-row {

      background: #06080d;

      border: 1px solid #171b26;

      border-left: 3px solid #38bdf8;

      border-radius: 6px;

      padding: 4px 6px;

    }

    .band-header {

      display: flex;

      justify-content: space-between;

      align-items: center;

      margin-bottom: 2px;

    }

    .band-left-group {

      display: flex;

      align-items: center;

      gap: 4px;

    }

    .tx-badge {

      font-size: 9px;

      font-weight: 900;

      padding: 1px 5px;

      border-radius: 3px;

      border: 1px solid #7f1d1d;

      background: #450a0a;

      color: #f87171;

    }

    .tx-badge.active {

      background: #dc2626;

      color: #fff;

      box-shadow: 0 0 10px #ef4444;

      border-color: #ef4444;

    }

    .rx-badge {

      font-size: 9px;

      font-weight: 900;

      padding: 1px 5px;

      border-radius: 3px;

      border: 1px solid #064e3b;

      background: #022c22;

      color: #34d399;

      cursor: pointer;

    }

    .rx-badge.active {

      background: #10b981;

      color: #000;

      box-shadow: 0 0 10px #10b981;

    }

    .btn-mode-pill {

      background: linear-gradient(180deg, #1e3a8a, #0f172a);

      border: 1px solid #38bdf8;

      color: #bae6fd;

      font-size: 9px;

      font-weight: 900;

      padding: 1px 6px;

      border-radius: 4px;

    }

    .btn-filter-pill {

      background: #1e293b;

      border: 1px solid #475569;

      color: #cbd5e1;

      font-size: 9px;

      font-weight: 800;

      padding: 1px 5px;

      border-radius: 4px;

    }

    .band-meta-right {

      display: flex;

      align-items: center;

      gap: 6px;

      font-size: 9px;

      font-family: monospace;

      color: #94a3b8;

    }



    .freq-cluster {

      display: flex;

      justify-content: space-between;

      align-items: flex-end;

    }

    .freq-digits-wrap {

      display: flex;

      align-items: baseline;

      font-family: "Courier New", Courier, monospace;

      font-weight: 900;

      color: #ffffff;

      line-height: 1;

    }

    .freq-mhz { font-size: 32px; letter-spacing: -1px; }

    .freq-dot { font-size: 26px; color: #64748b; margin: 0 1px; }

    .freq-khz { font-size: 32px; letter-spacing: -1px; }

    .freq-hz { font-size: 18px; color: #cbd5e1; margin-left: 2px; }



    .s-meter-strip {

      display: flex;

      flex-direction: column;

      gap: 2px;

      width: 140px;

    }

    .meter-ticks {

      display: flex;

      justify-content: space-between;

      font-size: 8px;

      font-family: monospace;

      color: #94a3b8;

      font-weight: 700;

    }

    .meter-dots-row {

      display: flex;

      gap: 3px;

      background: #020617;

      padding: 2px;

      border-radius: 2px;

      border: 1px solid #1e293b;

    }

    .s-dot {

      flex: 1;

      height: 6px;

      background: #1e293b;

      border-radius: 1px;

      transition: background 0.1s;

    }

    .s-dot.on-green { background: #22c55e; box-shadow: 0 0 3px #22c55e; }

    .s-dot.on-red { background: #ef4444; box-shadow: 0 0 3px #ef4444; }



    /* Scope Canvas */

    .scope-box {

      background: #03060c;

      border: 1px solid #1e293b;

      border-radius: 6px;

      padding: 4px;

      display: flex;

      flex-direction: column;

      gap: 2px;

    }

    .scope-header-bar {

      display: flex;

      justify-content: space-between;

      align-items: center;

      font-size: 9px;

      font-family: monospace;

      font-weight: 800;

      color: #94a3b8;

      padding: 1px 4px;

      background: #090d16;

      border-radius: 3px;

    }

    .scope-title-badge {

      display: flex;

      align-items: center;

      gap: 4px;

    }

    .scope-pill-main {

      background: #dc2626;

      color: #fff;

      padding: 1px 4px;

      border-radius: 2px;

      font-size: 8px;

    }

    .scope-pill-center {

      background: #0284c7;

      color: #fff;

      padding: 1px 4px;

      border-radius: 2px;

      font-size: 8px;

    }



    .canvas-container {

      position: relative;

      width: 100%;

      height: 158px;

      background: #000;

      border: 1px solid #1e293b;

      border-radius: 4px;

      overflow: hidden;

    }

    #scopeCanvas {

      width: 100%;

      height: 100%;

      display: block;

    }



    .scope-grid-labels {

      display: flex;

      justify-content: space-between;

      font-size: 8px;

      font-family: monospace;

      color: #64748b;

      padding: 1px 4px 0;

    }



    .scope-controls-row {

      display: grid;

      grid-template-columns: 1fr 1fr;

      gap: 8px;

      margin-top: 8px;

    }

    .btn-scope-tune {

      background: linear-gradient(180deg, #1e293b, #0f172a);

      border: 1px solid #334155;

      color: #e2e8f0;

      padding: 8px 12px;

      border-radius: 8px;

      font-size: 12px;

      font-weight: 800;

      display: flex;

      align-items: center;

      justify-content: center;

      gap: 6px;

      cursor: pointer;

      box-shadow: 0 2px 4px rgba(0,0,0,0.5);

    }

    .btn-scope-tune:active, .btn-scope-tune.pulsing {

      background: #0284c7;

      color: #fff;

      transform: scale(0.97);

    }



    .rig-status-strip {

      display: flex;

      justify-content: space-between;

      font-size: 9px;

      font-family: monospace;

      color: #64748b;

      padding: 4px 2px 0;

    }



    /* ========================================================================

       SHARED PTT & VOICE COMMUNICATIONS PANEL

       ======================================================================== */

    .ptt-panel {

      background: #0f172a;

      border: 1px solid #1e293b;

      border-radius: 16px;

      padding: 14px;

      display: flex;

      flex-direction: column;

      align-items: center;

      gap: 10px;

      box-shadow: 0 4px 14px rgba(0,0,0,0.6);

    }



    .btn-ptt {

      width: 100%;

      background: linear-gradient(180deg, #1e293b, #0f172a);

      border: 3px solid #334155;

      border-radius: 16px;

      padding: 18px 12px;

      color: #f8fafc;

      font-size: 18px;

      font-weight: 900;

      letter-spacing: 0.5px;

      display: flex;

      flex-direction: column;

      align-items: center;

      justify-content: center;

      gap: 4px;

      cursor: pointer;

      box-shadow: 0 6px 16px rgba(0,0,0,0.6);

      transition: all 0.12s ease-out;

      outline: none;

      -webkit-tap-highlight-color: transparent;

      user-select: none;

      -webkit-user-select: none;

      -moz-user-select: none;

      touch-action: none;

    }

        .ptt-main-wrap {
      display: inline-flex;
      align-items: center;
      justify-content: center;
      gap: 8px;
    }
    .ptt-tx-icon {
      width: 22px;
      height: 22px;
      flex-shrink: 0;
      color: #38bdf8;
      transition: color 0.15s ease;
    }
    .btn-ptt.active .ptt-tx-icon,
    .btn-ptt:active .ptt-tx-icon {
      color: #ffffff;
    }
    .btn-ptt * {

      pointer-events: none;

      user-select: none;

      -webkit-user-select: none;

    }

    .btn-ptt:active, .btn-ptt.active {

      background: linear-gradient(180deg, #dc2626, #991b1b);

      border-color: #ef4444;

      box-shadow: 0 0 24px rgba(239, 68, 68, 0.8), inset 0 0 12px rgba(0,0,0,0.4);

      transform: scale(0.98);

      color: #fff;

    }

    .btn-ptt.locked {

      background: #111827 !important;

      border-color: #374151 !important;

      color: #9ca3af !important;

      box-shadow: none !important;

      cursor: pointer;

    }

    .btn-ptt.locked .ptt-sub {

      color: #fbbf24 !important;

      font-weight: 700;

    }



    .ptt-sub {

      font-size: 11px;

      font-weight: 500;

      color: #94a3b8;

    }

    .btn-ptt.active .ptt-sub {

      color: #fecaca;

    }



    .speaker-card {

      width: 100%;

      background: #090d16;

      border: 1px solid #1e293b;

      border-radius: 10px;

      padding: 8px 12px;

      display: flex;

      align-items: center;

      justify-content: space-between;

      font-size: 12px;

    }

    .speaker-label { color: #94a3b8; font-size: 11px; }

    .speaker-name { font-weight: 800; color: #38bdf8; font-family: monospace; }



    /* 4.2 TOGGLE BUTTON (Styled like THEME button: Blue when ON, Gray when OFF) */

    .btn-ptt-toggle-mode {

      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, monospace;

      font-size: 10.5px;

      font-weight: 800;

      padding: 3px 9px;

      border-radius: 6px;

      cursor: pointer;

      letter-spacing: 0.6px;

      transition: all 0.15s ease;

      display: inline-flex;

      align-items: center;

      justify-content: center;

      outline: none;

      user-select: none;

      -webkit-user-select: none;

    }

    /* TOGGLE OFF: ปุ่มสีเทา แสดงการปิดระบบ toggle */

    .btn-ptt-toggle-mode.toggle-off {

      background: #1e293b;

      border: 1px solid #475569;

      color: #94a3b8;

      box-shadow: 0 2px 4px rgba(0, 0, 0, 0.3);

    }

    .btn-ptt-toggle-mode.toggle-off:hover {

      background: #334155;

      color: #cbd5e1;

      border-color: #64748b;

    }

    /* TOGGLE ON: ปุ่มสีฟ้า แสดงการเปิดใช้งาน */

    .btn-ptt-toggle-mode.toggle-on {

      background: linear-gradient(180deg, #0284c7, #0369a1);

      border: 1px solid #38bdf8;

      color: #ffffff;

      box-shadow: 0 0 10px rgba(56, 189, 248, 0.5);

    }

    .btn-ptt-toggle-mode.toggle-on:hover {

      background: #0284c7;

      box-shadow: 0 0 14px rgba(56, 189, 248, 0.7);

    }

    .btn-ptt-toggle-mode:active {

      transform: scale(0.95);

    }



        /* SPEAKER MUTE BUTTON */
    .btn-speaker-mute {
      font-size: 13px;
      padding: 3px 8px;
      height: 24px;
      border-radius: 6px;
      cursor: pointer;
      transition: all 0.15s ease;
      display: inline-flex;
      align-items: center;
      justify-content: center;
      outline: none;
      user-select: none;
      -webkit-user-select: none;
    }
    .btn-speaker-mute.unmuted {
      background: #1e293b;
      border: 1px solid #475569;
      color: #38bdf8;
      box-shadow: 0 2px 4px rgba(0, 0, 0, 0.3);
    }
    .btn-speaker-mute.unmuted:hover {
      background: #334155;
      color: #7dd3fc;
      border-color: #38bdf8;
    }
    .btn-speaker-mute.muted {
      background: linear-gradient(180deg, #dc2626, #991b1b);
      border: 1px solid #ef4444;
      color: #fff;
      box-shadow: 0 0 10px rgba(239, 68, 68, 0.6);
    }
    .btn-speaker-mute.muted:hover {
      background: #dc2626;
      box-shadow: 0 0 14px rgba(239, 68, 68, 0.8);
    }
    .btn-speaker-mute:active {
      transform: scale(0.92);
    }

/* PTT LOCK BUTTON */

    .btn-ptt-lock {

      font-size: 13px;

      padding: 3px 8px;

      height: 24px;

      border-radius: 6px;

      cursor: pointer;

      transition: all 0.15s ease;

      display: inline-flex;

      align-items: center;

      justify-content: center;

      outline: none;

      user-select: none;

      -webkit-user-select: none;

    }

    .btn-ptt-lock.unlocked {

      background: #1e293b;

      border: 1px solid #475569;

      color: #38bdf8;

      box-shadow: 0 2px 4px rgba(0, 0, 0, 0.3);

    }

    .btn-ptt-lock.unlocked:hover {

      background: #334155;

      color: #7dd3fc;

      border-color: #38bdf8;

    }

    .btn-ptt-lock.locked {

      background: linear-gradient(180deg, #dc2626, #991b1b);

      border: 1px solid #ef4444;

      color: #ffffff;

      box-shadow: 0 0 10px rgba(239, 68, 68, 0.6);

    }

    .btn-ptt-lock.locked:hover {

      background: #dc2626;

      box-shadow: 0 0 14px rgba(239, 68, 68, 0.8);

    }

    .btn-ptt-lock:active {

      transform: scale(0.92);

    }

    .btn-ptt.ptt-locked {

      opacity: 0.75;

      filter: grayscale(0.25);

    }



    /* ONLINE USERS CARD */

    .user-list-card {

      background: #0f172a;

      border: 1px solid #1e293b;

      border-radius: 14px;

      padding: 10px 14px;

      display: flex;

      flex-direction: column;

      gap: 8px;

      box-shadow: 0 4px 12px rgba(0,0,0,0.5);

    }



    /* REAL-TIME AUDIO DIAGNOSTIC MONITOR */

    .audio-diag-card {

      background: #090d16;

      border: 1px solid #1e293b;

      border-radius: 12px;

      padding: 10px 12px;

      margin-top: 10px;

      display: flex;

      flex-direction: column;

      gap: 7px;

      box-shadow: 0 4px 14px rgba(0,0,0,0.45);

      pointer-events: auto !important;

      opacity: 1 !important;

    }

    .audio-diag-header {

      display: flex;

      justify-content: space-between;

      align-items: center;

      font-size: 11.5px;

    }

    .audio-diag-title {

      font-weight: 700;

      color: #cbd5e1;

      display: flex;

      align-items: center;

      gap: 6px;

    }

    .diag-dot {

      width: 8px;

      height: 8px;

      border-radius: 50%;

      background: #64748b;

      display: inline-block;

      transition: all 0.15s ease;

    }

    .diag-dot.active {

      background: #22c55e;

      box-shadow: 0 0 8px #22c55e;

    }

    .diag-vox-badge {

      font-size: 10px;

      font-weight: 800;

      padding: 2px 7px;

      border-radius: 4px;

      font-family: monospace;

      letter-spacing: 0.3px;

    }

    .diag-vox-badge.standby {

      background: #1e293b;

      color: #94a3b8;

      border: 1px solid #334155;

    }

    .diag-vox-badge.active {

      background: linear-gradient(135deg, #15803d, #22c55e);

      color: #ffffff;

      border: 1px solid #4ade80;

      box-shadow: 0 0 8px rgba(34, 197, 94, 0.4);

    }

    .audio-meter-container {

      width: 100%;

      height: 10px;

      background: #0f172a;

      border: 1px solid #1e293b;

      border-radius: 5px;

      position: relative;

      overflow: hidden;

    }

    .audio-meter-bar {

      height: 100%;

      width: 0%;

      background: linear-gradient(90deg, #10b981 0%, #06b6d4 50%, #f59e0b 80%, #ef4444 100%);

      transition: width 0.06s linear;

      border-radius: 4px;

    }

    .audio-meter-thresh-marker {

      position: absolute;

      top: 0;

      bottom: 0;

      width: 2px;

      background: #fbbf24;

      box-shadow: 0 0 4px #fbbf24;

      z-index: 2;

    }

    .diag-waveform-canvas {

      width: 100%;

      height: 48px;

      background: #040711;

      border: 1px solid #1e293b;

      border-radius: 6px;

      display: block;

    }

    .audio-diag-metrics {

      display: flex;

      justify-content: space-between;

      align-items: center;

      font-size: 11px;

      padding: 0 4px;

      color: #94a3b8;

    }

    .metric-item {

      display: flex;

      align-items: center;

      gap: 4px;

    }

    .metric-lbl {

      color: #64748b;

      font-size: 10.5px;

    }

    .metric-val {

      font-family: monospace;

      font-weight: 800;

      color: #38bdf8;

    }

    .user-list-header {

      display: flex;

      justify-content: space-between;

      align-items: center;

      font-size: 11.5px;

      color: #94a3b8;

      font-weight: 600;

    }

    .user-chips {

      display: flex;

      flex-direction: column;

      gap: 7px;

      width: 100%;

    }

    .user-chip {

      background: rgba(15, 23, 42, 0.7);

      border: 1.5px solid rgba(255, 255, 255, 0.12);

      border-radius: 9999px;

      padding: 7px 14px;

      font-size: 13px;

      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;

      color: #f1f5f9;

      display: flex;

      align-items: center;

      width: 100%;

      box-sizing: border-box;

      transition: all 0.2s ease;

    }

    .user-status-dot {

      width: 13px;

      height: 13px;

      min-width: 13px;

      border-radius: 50%;

      background: #10b981;

      box-shadow: 0 0 10px rgba(16, 185, 129, 0.8), 0 0 4px #10b981;

      margin-right: 10px;

    }

    .user-status-dot.speaking {

      background: #ef4444;

      box-shadow: 0 0 12px rgba(239, 68, 68, 0.9), 0 0 4px #ef4444;

      animation: pulse-speaker 1.2s infinite alternate;

    }

    @keyframes pulse-speaker {

      from { transform: scale(1); opacity: 1; }

      to { transform: scale(1.3); opacity: 0.7; }

    }

    .user-chip-name {

      font-weight: 800;

      color: #ffffff;

      font-size: 13px;

      letter-spacing: 0.3px;

    }

    .user-chip-name.is-me {

      color: #38bdf8;

      text-shadow: 0 0 8px rgba(56, 189, 248, 0.4);

    }

    .user-chip-status {

      font-size: 12px;

      margin-left: 6px;

    }

    .user-chip-status.speaking {

      color: #ef4444;

      font-weight: 600;

    }

    .user-chip-status.standby {

      color: #94a3b8;

      font-weight: 500;

    }



    /* ========================================================================

       OFFICIAL LOGOUT PROGRESS MODAL STYLES

       ======================================================================== */

    .logout-modal-card {

      max-width: 320px !important;

      text-align: center;

      align-items: center;

      padding: 24px 20px !important;

      background: radial-gradient(circle at top, #1e293b 0%, #0b1120 100%) !important;

      border: 1px solid rgba(56, 189, 248, 0.4) !important;

      box-shadow: 0 0 35px rgba(2, 132, 199, 0.25), 0 20px 40px rgba(0, 0, 0, 0.8) !important;

      border-radius: 20px !important;

      animation: logoutPopIn 0.25s cubic-bezier(0.16, 1, 0.3, 1) forwards;

      position: relative;

      overflow: hidden;

    }

    @keyframes logoutPopIn {

      from { opacity: 0; transform: scale(0.92); }

      to { opacity: 1; transform: scale(1); }

    }

    .logout-spinner-wrap {

      position: relative;

      width: 64px;

      height: 64px;

      display: flex;

      align-items: center;

      justify-content: center;

      margin: 4px 0 10px 0;

    }

    .logout-spinner-ring {

      position: absolute;

      width: 100%;

      height: 100%;

      border-radius: 50%;

      border: 3px solid rgba(56, 189, 248, 0.15);

      border-top-color: #38bdf8;

      border-right-color: #0284c7;

      animation: logoutSpin 0.85s linear infinite;

    }

    @keyframes logoutSpin {

      to { transform: rotate(360deg); }

    }

    .logout-icon-center {

      font-size: 26px;

      animation: logoutPulse 1.2s ease-in-out infinite;

    }

    @keyframes logoutPulse {

      0%, 100% { transform: scale(1); opacity: 0.9; }

      50% { transform: scale(1.15); opacity: 1; }

    }

    .logout-modal-title {

      font-size: 17px;

      font-weight: 800;

      color: #f8fafc;

      letter-spacing: 0.5px;

      margin-bottom: 4px;

    }

    .logout-modal-sub {

      font-size: 12px;

      color: #94a3b8;

      display: flex;

      align-items: center;

      justify-content: center;

      gap: 5px;

      flex-wrap: wrap;

    }

    .logout-user-tag {

      color: #38bdf8;

      font-weight: 700;

      background: rgba(14, 165, 233, 0.15);

      border: 1px solid rgba(56, 189, 248, 0.3);

      border-radius: 6px;

      padding: 1px 7px;

    }

    .logout-bar-track {

      width: 100%;

      height: 4px;

      background: rgba(30, 41, 59, 0.8);

      border-radius: 4px;

      overflow: hidden;

      margin: 10px 0 4px 0;

    }

    .logout-bar-progress {

      width: 0%;

      height: 100%;

      background: linear-gradient(90deg, #0284c7, #38bdf8, #10b981);

      border-radius: 4px;

      animation: logoutBarFill 0.9s cubic-bezier(0.4, 0, 0.2, 1) forwards;

    }

    @keyframes logoutBarFill {

      0% { width: 0%; }

      60% { width: 75%; }

      100% { width: 100%; }

    }

    .logout-status-hint {

      font-size: 10.5px;

      color: #64748b;

      margin-top: 2px;

    }



    /* ========================================================================

       SETTINGS & MODALS

       ======================================================================== */

    .modal-backdrop {

      position: fixed;

      top: 0; left: 0; right: 0; bottom: 0;

      background: rgba(0,0,0,0.8);

      backdrop-filter: blur(4px);

      display: none;

      align-items: center;

      justify-content: center;

      z-index: 999;

      padding: 12px;

    }

    .modal-backdrop.open { display: flex; }

    .modal-content {

      background: #0f172a;

      border: 1px solid #334155;

      border-radius: 16px;

      width: 100%;

      max-width: 440px;

      padding: 18px;

      display: flex;

      flex-direction: column;

      gap: 14px;

      box-shadow: 0 10px 30px rgba(0,0,0,0.9);

      max-height: 90vh;

      overflow-y: auto;

      -webkit-overflow-scrolling: touch;

      box-sizing: border-box;

    }

    .modal-content > * {

      flex-shrink: 0;

    }

    .modal-header {

      display: flex;

      justify-content: space-between;

      align-items: center;

      border-bottom: 1px solid #1e293b;

      padding-bottom: 8px;

    }

    .modal-title { font-size: 14px; font-weight: 800; color: #fff; }

    .modal-close {

      background: none;

      border: none;

      color: #94a3b8;

      font-size: 16px;

      cursor: pointer;

      padding: 4px;

    }



    .form-group {

      display: flex;

      flex-direction: column;

      gap: 6px;

    }

    .form-label {

      font-size: 12px;

      font-weight: 700;

      color: #cbd5e1;

    }

    .form-sub {

      font-size: 11px;

      color: #94a3b8;

      line-height: 1.4;

    }

    .form-input {

      background: #020617;

      border: 1px solid #334155;

      border-radius: 8px;

      padding: 8px 10px;

      color: #f8fafc;

      font-size: 13px;

      outline: none;

      box-sizing: border-box;

      width: 100%;

      max-width: 100%;

    }

    .form-input:focus {

      border-color: #38bdf8;

      box-shadow: 0 0 8px rgba(56, 189, 248, 0.3);

    }

    input[type=number]::-webkit-inner-spin-button, 

    input[type=number]::-webkit-outer-spin-button { 

      -webkit-appearance: none; 

      margin: 0; 

    }

    input[type=number] { 

      -moz-appearance: textfield; 

    }

    .form-select {

      background: #020617;

      border: 1px solid #334155;

      border-radius: 8px;

      padding: 8px 10px;

      color: #f8fafc;

      font-size: 12px;

      outline: none;

      box-sizing: border-box;

      width: 100%;

      max-width: 100%;

    }



    /* Cards in settings */

    .tone-card {

      background: #020617;

      border: 1px solid #1e293b;

      border-radius: 10px;

      padding: 10px;

      display: flex;

      flex-direction: column;

      gap: 8px;

      box-sizing: border-box;

      width: 100%;

      flex-shrink: 0;

      overflow: hidden;

    }

    .tone-select-row {

      display: flex;

      gap: 6px;

      align-items: center;

    }

    .btn-preview-tone {

      background: #1e293b;

      border: 1px solid #38bdf8;

      color: #38bdf8;

      padding: 7px 10px;

      border-radius: 8px;

      font-size: 11px;

      font-weight: 700;

      white-space: nowrap;

      cursor: pointer;

      display: flex;

      align-items: center;

      gap: 4px;

    }

    .btn-preview-tone:active {

      background: #38bdf8;

      color: #000;

    }

    .custom-upload-box {

      display: flex;

      align-items: center;

      gap: 8px;

      background: #090d16;

      border: 1px dashed #334155;

      border-radius: 8px;

      padding: 6px 10px;

    }

    .btn-file-select {

      background: #334155;

      border: none;

      color: #f8fafc;

      padding: 4px 8px;

      border-radius: 6px;

      font-size: 11px;

      cursor: pointer;

    }

    .file-status-label {

      font-size: 11px;

      color: #94a3b8;

      font-family: monospace;

      overflow: hidden;

      text-overflow: ellipsis;

      white-space: nowrap;

    }



    /* Hardware Key Card */

    .ptt-key-card {

      background: #020617;

      border: 1px solid #1e293b;

      border-radius: 10px;

      padding: 10px;

      display: flex;

      flex-direction: column;

      gap: 8px;

    }

    .ptt-key-display {

      display: flex;

      align-items: center;

      justify-content: space-between;

      background: #090d16;

      border: 1px solid #334155;

      border-radius: 8px;

      padding: 8px 12px;

    }

    .ptt-key-badge {

      background: #1e293b;

      border: 1px solid #38bdf8;

      color: #38bdf8;

      font-family: monospace;

      font-size: 11px;

      font-weight: 800;

      padding: 3px 8px;

      border-radius: 6px;

    }

    .key-actions-row {

      display: flex;

      gap: 6px;

      align-items: center;

    }

    .btn-capture-key {

      background: linear-gradient(180deg, #1e293b, #0f172a);

      border: 1px solid #f59e0b;

      color: #fbbf24;

      padding: 8px 12px;

      border-radius: 8px;

      font-size: 12px;

      font-weight: 800;

      cursor: pointer;

      display: flex;

      align-items: center;

      justify-content: center;

      gap: 6px;

      transition: all 0.15s;

    }

    .btn-capture-key.capturing {

      background: #b45309;

      color: #fff;

      animation: pulse-capture 1s infinite alternate;

    }

    @keyframes pulse-capture {

      from { border-color: #fbbf24; box-shadow: 0 0 6px #f59e0b; }

      to { border-color: #ef4444; box-shadow: 0 0 14px #ef4444; }

    }

    .btn-reset-key {

      background: #1e293b;

      border: 1px solid #334155;

      color: #94a3b8;

      padding: 8px 10px;

      border-radius: 8px;

      font-size: 11px;

      cursor: pointer;

      white-space: nowrap;

    }



    .btn-save {

      background: #2563eb;

      color: #fff;

      border: none;

      padding: 10px;

      border-radius: 8px;

      font-weight: 700;

      cursor: pointer;

      margin-top: 4px;

    }

    .btn-save:hover { background: #1d4ed8; }

  </style>

</head>

<body>

  <div class="container">

    <!-- ====================================================================

         TOP BAR: DYNAMIC BRANDING HEADER

         ==================================================================== -->

    <header class="top-bar">

      <!-- Classic Header Branding (IC-2300) -->

      <div id="brand-classic" class="brand-group">

        <!-- 1. icon ด้านในเขียนว่า ICOM -->

        <div class="brand-badge-icom" title="KCLINK RSC-1">
      <img class="kclink-logo-img" src="data:image/png;base64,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" alt="KCLINK RSC-1" />
    </div>

        <!-- 2 & 3. ชื่อหัวข้อ KCLINK RSC-1 และ REMOTE STATION CONTROL -->

        <div class="brand-title-wrap">

          <div class="brand-title">KCLINK RSC-1</div>

          <div id="header-active-link-badge" onclick="openSettingsModal()" class="header-link-pill offline" title="แตะเพื่อเลือกหรือจัดการลิ้งก์สถานี">📡 1. Local</div>

        </div>

      </div>



      <!-- Scope Header Branding (ICOM White) -->

      <div id="brand-scope" class="brand-group" style="display: none;">

        <div class="brand-badge-icom" title="KCLINK RSC-1">
      <img class="kclink-logo-img" src="data:image/png;base64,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" alt="KCLINK RSC-1" />
    </div>

        <div class="brand-title-wrap">

          <div class="brand-title">KCLINK RSC-1</div>

          <div id="scope-header-active-link-badge" onclick="openSettingsModal()" class="header-link-pill offline" title="แตะเพื่อเลือกหรือจัดการลิ้งก์สถานี">📡 1. Local</div>

        </div>

      </div>



      <!-- 4. ชิดทางขวาสุด: คอลัมน์ซ้าย (เวลาบน + ONLINE/OFFLINE ล่างตรงกัน) และปุ่มฟันเฟืองด้านขวาตรงกลางขนาดเท่าความสูงรวม -->

      <div id="header-right" class="header-right-group">

        <div class="header-status-col">

          <span id="live-clock" class="header-clock">--:--</span>

          <span id="header-conn-badge" class="conn-badge offline">OFFLINE</span>

        </div>

        <button id="header-settings-btn" onclick="openSettingsModal()" class="header-gear-btn" title="ตั้งค่าระบบ">

          <svg width="22" height="22" fill="none" stroke="currentColor" viewBox="0 0 24 24">

            <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M10.325 4.317c.426-1.756 2.924-1.756 3.35 0a1.724 1.724 0 002.573 1.066c1.543-.94 3.31.826 2.37 2.37a1.724 1.724 0 001.065 2.572c1.756.426 1.756 2.924 0 3.35a1.724 1.724 0 00-1.066 2.573c.94 1.543-.826 3.31-2.37 2.37a1.724 1.724 0 00-2.572 1.065c-.426 1.756-2.924 1.756-3.35 0a1.724 1.724 0 00-2.573-1.066c-1.543.94-3.31-.826-2.37-2.37a1.724 1.724 0 00-1.065-2.572c-1.756-.426-1.756-2.924 0-3.35a1.724 1.724 0 001.066-2.573c-.94-1.543.826-3.31 2.37-2.37.996.608 2.296.07 2.572-1.065z"></path>

            <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M15 12a3 3 0 11-6 0 3 3 0 016 0z"></path>

          </svg>

        </button>

      </div>

      <!-- Hidden legacy elements for JS compatibility -->

      <div id="conn-pill" style="display:none;"><span id="conn-text"></span></div>

    </header>



    <!-- SECTION 2: OPERATOR LOGIN & STATUS STRIP -->

    <div id="user-strip" class="user-strip">

      <!-- ด้านซ้าย: รูปคน + สถานะ OFFLINE / STANDBY / TALKING + นามเรียกขาน -->

      <div class="user-operator-status">

        <div id="user-avatar-icon" class="user-avatar-icon offline">

          <svg width="18" height="18" viewBox="0 0 24 24" fill="currentColor">

            <path d="M12 12c2.21 0 4-1.79 4-4s-1.79-4-4-4-4 1.79-4 4 1.79 4 4 4zm0 2c-2.67 0-8 1.34-8 4v2h16v-2c0-2.66-5.33-4-8-4z"/>

          </svg>

        </div>

        <div class="user-status-info">

          <span id="user-status-label" class="user-status-text offline">OFFLINE</span>

          <span id="my-callsign-display" class="user-callsign-badge" style="display:none !important;"></span>

        </div>

      </div>



      <!-- ด้านขวา: ปุ่ม เข้าสู่ระบบ (สีเทา) / ออกจากระบบ (สีน้ำเงินขาว) -->

      <div class="user-actions">

        <button id="btn-login-trigger" onclick="handleDirectLogin()" class="btn-auth-action btn-auth-gray" title="แตะเพื่อเข้าสู่ระบบทันที">

          <span>🔑 เข้าสู่ระบบ</span>

        </button>

        <button id="btn-logout-trigger" onclick="handleLogout()" class="btn-auth-action btn-auth-blue" style="display: none;" title="แตะเพื่อออกจากระบบ">

          <span>🚪 ออกจากระบบ</span>

        </button>

        <button id="btn-exit-app" onclick="handleExitApp()" class="btn-auth-action btn-auth-exit" title="ปิดโปรแกรมและออกจากระบบ Android สมบูรณ์">

          <span><svg width="12" height="12" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round" style="display:inline-block; vertical-align:middle; margin-right:3px;"><path d="M18.36 6.64a9 9 0 1 1-12.73 0"></path><line x1="12" y1="2" x2="12" y2="12"></line></svg>ปิดโปรแกรม</span>

        </button>

      </div>



      <!-- Hidden legacy elements for JS backward compatibility -->

      <div style="display:none;">

        <div id="user-info-logged-in"></div>

        <div id="user-info-logged-out"></div>

        <button id="btn-mic-toggle"></button>

        <span id="mic-status-icon"></span>

        <span id="mic-status-text"></span>

      </div>

    </div>



    <!-- ====================================================================

         SECTIONS 3, 4, 5: MAIN RADIO CONTROLS & TELEMETRY

         (Dimmed & non-interactive when offline, normal when logged in)

         ==================================================================== -->

    <div id="radio-main-controls" class="radio-main-controls locked">

      <!-- SECTION 3: RADIO TRANSCEIVER BEZEL (3.1, 3.2, 3.3) -->

      <div class="radio-bezel-classic">

        <!-- 3.1 Bezel Header -->

        <div class="bezel-header">

          <!-- ด้านซ้ายสุด: เปลี่ยนข้อความจาก "ICOM IC-2300H VHF FM TRANSCEIVER" ไปเป็น "VHF RADIO TRANSCEIVER" -->

          <div class="bezel-model">VHF RADIO TRANSCEIVER</div>



          <!-- จากด้านขวาสุด: ถัดมาปุ่มเปลี่ยนสีหน้าจอ (ไม่มีคำว่า LCD:) และขวาสุดปุ่มสลับ THEME1 / THEME2 -->

          <div class="bezel-header-right">

            <!-- ถัดมา: ปุ่มสีส้ม, สีเขียว, สีฟ้าน้ำเงิน และสีแดงสว่าง สำหรับเปลี่ยนสีหน้าจอ ปรากฏเมื่ออยู่ใน THEME1 ถ้าอยู่ใน THEME2 ปุ่มเหล่านี้จะไม่ปรากฏ -->

            <div id="theme1-color-picker" class="color-picker-circles">

              <div onclick="setLcdColor('amber')" id="btn-color-amber" class="btn-color" style="background: #f59e0b;" title="หน้าจอสีส้ม (Amber)"></div>

              <div onclick="setLcdColor('green')" id="btn-color-green" class="btn-color" style="background: #22c55e;" title="หน้าจอสีเขียว (Green)"></div>

              <div onclick="setLcdColor('blue')" id="btn-color-blue" class="btn-color" style="background: #0284c7;" title="หน้าจอสีฟ้าน้ำเงิน (Blue)"></div>

              <div onclick="setLcdColor('red')" id="btn-color-red" class="btn-color" style="background: #ef4444;" title="หน้าจอสีแดงสว่าง (Bright Red)"></div>

            </div>

            <!-- ขวาสุด: ปุ่มสลับ theme กด 1 ครั้งจาก THEME1 เป็น THEME2 สลับไปมา -->

            <button id="btn-theme-toggle" type="button" onclick="toggleTheme()" class="btn-theme-toggle" title="แตะเพื่อสลับธีมหน้าจอ (THEME 1 / THEME 2)">

              <span id="theme-toggle-label">THEME 1</span>

            </button>

          </div>

        </div>



        <!-- 3.2 Screen Area: ถ้าเลือก THEME1 แสดงจอ LCD สีส้ม/เขียว, ถ้าเลือก THEME2 แสดงจอ IC-9700 Waterfall -->

        <div class="radio-screen-area">

          <!-- THEME 1: Classic LCD Screen (Amber or Green) -->

          <div id="screen-theme-1">

            <div id="lcd-screen" class="lcd-screen amber">

              <!-- Top Row Indicators -->

              <div class="lcd-top-row">

                <div class="lcd-badges">

                  <span id="c-tag-power" class="lcd-tag active" style="font-weight:900;">HIGH</span>

                  <span class="lcd-tag">T-SQL</span>

                  <span class="lcd-tag">SKIP</span>

                  <span class="lcd-tag">REV</span>

                  <span class="lcd-tag active">FM</span>

                  <span class="lcd-tag active">TONE</span>

                </div>

                <div class="lcd-badges">

                  <span class="lcd-tag active">SQL</span>

                  <span id="c-tag-busy" onclick="toggleRxSimulation()" class="lcd-tag lcd-tag-busy" title="แตะเพื่อทดสอบรับสัญญาณ RX">BUSY</span>

                  <span id="c-tag-tx" class="lcd-tag lcd-tag-tx">TX</span>

                </div>

              </div>



              <!-- Frequency Display -->

              <div class="lcd-freq-row">

                <div>

                  <span id="classic-freq-large" class="freq-large">145.000</span>

                  <span id="classic-freq-small" class="freq-small">00</span>

                </div>

                <div class="freq-meta">

                  <div id="classic-ch-num" class="signal-text" style="font-size: 21px; font-weight: 900; letter-spacing: -0.5px; display: flex; align-items: center; justify-content: flex-end;"><span class="lcd-mem-badge">M</span><span style="display:inline-block; min-width:30px; text-align:right;">1</span></div>

                </div>

              </div>



              <!-- S/RF Meter (12 Bars) -->

              <div class="meter-section">

                <div class="scale-labels">

                  <span>S</span>

                  <div class="scale-ticks">

                    <span>1</span><span>3</span><span>5</span><span>7</span><span>9</span><span>+20</span><span>+40</span><span>+60dB</span>

                  </div>

                </div>

                <div class="bars-container">

                  <div id="c-bar-1" class="meter-bar"></div>

                  <div id="c-bar-2" class="meter-bar"></div>

                  <div id="c-bar-3" class="meter-bar"></div>

                  <div id="c-bar-4" class="meter-bar"></div>

                  <div id="c-bar-5" class="meter-bar"></div>

                  <div id="c-bar-6" class="meter-bar"></div>

                  <div id="c-bar-7" class="meter-bar"></div>

                  <div id="c-bar-8" class="meter-bar"></div>

                  <div id="c-bar-9" class="meter-bar"></div>

                  <div id="c-bar-10" class="meter-bar"></div>

                  <div id="c-bar-11" class="meter-bar"></div>

                  <div id="c-bar-12" class="meter-bar"></div>

                </div>

              </div>

            </div>

          </div>



          <!-- THEME 2: IC-9700 Waterfall & Spectrum Screen -->

          <div id="screen-theme-2" style="display: none;">

            <div class="ic-screen">

              <!-- Main VFO Strip -->

              <div class="band-row">

                <div class="band-header">

                  <div class="band-left-group">

                    <span id="badge-tx" class="tx-badge">TX</span>

                    <span id="badge-busy" onclick="toggleRxSimulation()" class="rx-badge" title="แตะเพื่อทดสอบรับสัญญาณ RX">BUSY</span>

                    <span class="btn-mode-pill">FM</span>

                    <span class="btn-filter-pill">FIL 1</span>

                  </div>

                  <div class="band-meta-right">

                    <span id="scope-mem-tag" style="color:#f59e0b; font-weight:800; font-size:16px;">M 1</span>

                  </div>

                </div>



                <div class="freq-cluster">

                  <div class="freq-digits-wrap">

                    <span id="main-mhz" class="freq-mhz">145</span>

                    <span class="freq-dot">.</span>

                    <span id="main-khz" class="freq-khz">000</span>

                    <span class="freq-dot">.</span>

                    <span id="main-hz" class="freq-hz">00</span>

                  </div>



                  <!-- Scope S-Meter Dots -->

                  <div class="s-meter-strip">

                    <div class="meter-ticks">

                      <span>S1</span><span>3</span><span>5</span><span>7</span><span>9</span><span>+60</span>

                    </div>

                    <div class="meter-dots-row">

                      <div id="sd-1" class="s-dot"></div>

                      <div id="sd-2" class="s-dot"></div>

                      <div id="sd-3" class="s-dot"></div>

                      <div id="sd-4" class="s-dot"></div>

                      <div id="sd-5" class="s-dot"></div>

                      <div id="sd-6" class="s-dot"></div>

                      <div id="sd-7" class="s-dot"></div>

                      <div id="sd-8" class="s-dot"></div>

                      <div id="sd-9" class="s-dot"></div>

                      <div id="sd-10" class="s-dot"></div>

                      <div id="sd-11" class="s-dot"></div>

                      <div id="sd-12" class="s-dot"></div>

                    </div>

                  </div>

                </div>

              </div>



              <!-- Spectrum & Waterfall Display Box -->

              <div class="scope-box">

                <div class="scope-header-bar">

                  <div class="scope-title-badge">

                    <span class="scope-pill-main">SPECTRUM & WATERFALL</span>

                    <span class="scope-pill-center">CENTER</span>

                  </div>

                  <span>SPAN: ±50kHz | REF: 0dB</span>

                </div>



                <div class="canvas-container">

                  <canvas id="scopeCanvas" width="560" height="158"></canvas>

                </div>



                <div class="scope-grid-labels">

                  <span>-50k</span>

                  <span>-25k</span>

                  <span style="color:#38bdf8; font-weight:800;">0 (CARRIER)</span>

                  <span>+25k</span>

                  <span>+50k</span>

                </div>

              </div>

            </div>

          </div>



          <!-- REAL SCREEN MODE: แสดงเฉพาะภาพในกรอบที่ตั้งค่าไว้ในเมนู "ตั้งค่าการแสดงผลหน้าจอจริง" -->

          <div id="screen-real-cam" style="display: none;">

            <div class="real-cam-box">

              <div class="real-cam-top-bar">

                <div class="real-cam-badge-live">

                  <span class="real-cam-dot"></span>

                  <span id="real-cam-status-label">LIVE REAL LCD DISPLAY</span>

                </div>

                <div class="real-cam-actions">

                  <span id="real-cam-timer-badge" style="color:#fbbf24; font-weight:700;">⚡ 30s</span>

                </div>

              </div>



              <div class="real-cam-viewport">

                <!-- แสดงเฉพาะภาพในกรอบสีเขียวที่ล็อกไว้ในเมนูตั้งค่าเป็นหน้าปัดวิทยุจริง -->

                <canvas id="real-screen-canvas" width="800" height="230"></canvas>



                <!-- Overlay สถานะกำลังจ่ายไฟเปิดกล้อง -->

                <div id="real-cam-loading-overlay" class="real-cam-status-overlay">

                  <div style="font-size:18px;">📷⚡</div>

                  <div id="real-cam-loading-text" style="color:#38bdf8; font-weight:700;">กำลังเชื่อมต่อภาพหน้าจอจริงจากกล้อง...</div>

                  <div style="font-size:9.5px; color:#64748b;">แสดงเฉพาะกรอบหน้าจอที่บันทึกไว้ในเมนู ตั้งค่าการแสดงผลหน้าจอจริง</div>

                </div>

              </div>

            </div>

          </div>

        </div>



        <!-- 3.3 Hardware Tuning Buttons & On-Demand Real Screen Button (RJ45 Mic Emulation) -->

        <div class="tuning-controls">

          <button id="btn-tune-dn-classic" onclick="sendTuneStep('DN')" class="btn-tune">

            <span>▼ TUNE DOWN</span>

          </button>

          <button id="btn-real-screen-toggle" type="button" onclick="toggleRealScreen()" class="btn-tune btn-real-screen" title="กดเพื่อเปิดไฟกล้องและแสดงหน้าจอ / กดอีกครั้งเพื่อกลับหน้าจอกราฟิกและตัดไฟกล้อง">

            <span id="real-screen-btn-label">📷 แสดงหน้าจอ</span>

          </button>

          <button id="btn-tune-up-classic" onclick="sendTuneStep('UP')" class="btn-tune">

            <span>▲ TUNE UP</span>

          </button>

        </div>



        <!-- Hidden legacy elements for JS compatibility -->

        <div style="display:none;">

          <div id="theme-view-classic"></div>

          <div id="theme-view-scope"></div>

          <button id="btn-tune-up-scope"></button>

          <button id="btn-tune-dn-scope"></button>

        </div>

      </div>



    <!-- ====================================================================

         SECTION 4: PTT BUTTON & STATUS (4.1 & 4.2)

         ==================================================================== -->

    <div class="ptt-panel">

      <!-- 4.1 PTT Transmit Button -->

      <button id="btn-ptt" class="btn-ptt" draggable="false" ondragstart="return false;" oncontextmenu="return false;">

        <span class="ptt-main-wrap"><svg class="ptt-tx-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><circle cx="12" cy="9" r="2.2" fill="currentColor"></circle><path d="M9.5 21L12 11.2L14.5 21"></path><line x1="10.3" y1="17.5" x2="13.7" y2="17.5"></line><path d="M7.8 5.2a6 6 0 0 0 0 7.6"></path><path d="M16.2 5.2a6 6 0 0 1 0 7.6"></path><path d="M4.8 2.8a10 10 0 0 0 0 12.4"></path><path d="M19.2 2.8a10 10 0 0 1 0 12.4"></path></svg><span id="ptt-main-label">PTT</span></span>

        <span id="ptt-sub-text" class="ptt-sub">กดค้างเพื่อพูด หรือใช้ปุ่มลดเสียง</span>

      </button>



      <!-- 4.2 Status Bar: ด้านซ้ายเปลี่ยนเป็นปุ่ม TOGGLE ON / TOGGLE OFF, ด้านขวาแสดงสถานะช่องความถี่ -->

      <div class="speaker-card">

        <div style="display:inline-flex; align-items:center; gap:6px;">

          <button id="btn-speaker-mute" type="button" onclick="toggleSpeakerMute()" class="btn-speaker-mute unmuted" title="เปิด/ปิด เสียงลำโพง (Mute)">
            <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round">
              <polygon points="11 5 6 9 2 9 2 15 6 15 11 19 11 5"></polygon>
              <path d="M15.54 8.46a5 5 0 0 1 0 7.07"></path>
              <path d="M19.07 4.93a10 10 0 0 1 0 14.14"></path>
            </svg>
          </button>

          <button id="btn-ptt-lock" type="button" onclick="togglePttLock()" class="btn-ptt-lock unlocked" title="ล็อค / ปลดล็อคคีย์ PTT (ไมค์พร้อมส่ง)">

            <svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round">

              <path d="M12 2a3 3 0 0 0-3 3v7a3 3 0 0 0 6 0V5a3 3 0 0 0-3-3z"></path>

              <path d="M19 10v2a7 7 0 0 1-14 0v-2"></path>

              <line x1="12" y1="19" x2="12" y2="22"></line>

              <line x1="8" y1="22" x2="16" y2="22"></line>

            </svg>

          </button>

          <button id="btn-ptt-toggle-mode" type="button" onclick="togglePttMode()" class="btn-ptt-toggle-mode toggle-off" title="สลับโหมด PTT (TOGGLE ON / TOGGLE OFF)">

            <span id="ptt-toggle-mode-label">TOGGLE OFF</span>

          </button>

        </div>

        <span id="current-speaker-text" class="speaker-name">(RadioSTB)</span>

      </div>

    </div>



    <!-- STANDBY OPERATORS / USER LIST -->

    <div class="user-list-card">

      <div class="user-list-header">

        <span>👥 สถานีที่ออนไลน์ / สแตนด์บายในระบบ:</span>

        <span id="active-user-count" style="font-family: monospace; font-weight: 800; color: #38bdf8;">0 สถานี</span>

      </div>

      <div id="active-users-list" class="user-chips">

        <!-- Rendered dynamically by renderOnlineUsers() -->

      </div>

    </div>



  </div> <!-- /radio-main-controls -->

  </div> <!-- /container -->



  <!-- ====================================================================

       SETTINGS MODAL (UNIFIED CONFIGURATION ENGINE)

       ==================================================================== -->

  <div id="settings-modal" class="modal-backdrop">

    <div class="modal-content">

      <div class="modal-header">

        <span class="modal-title">⚙️ ตั้งค่าระบบ KCLINK RSC-1</span>

        <button onclick="closeSettingsModal()" class="modal-close" title="ปิดหน้าตั้งค่า" style="width:34px; height:34px; padding:0; border-radius:10px; border:none; background:linear-gradient(180deg,#ff2b2b,#dc2626); color:#ffffff; display:flex; align-items:center; justify-content:center; cursor:pointer; box-shadow:0 2px 8px rgba(220,38,38,0.45); flex-shrink:0;"><svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="#ffffff" stroke-width="3.8" stroke-linecap="round"><line x1="6" y1="6" x2="18" y2="18"></line><line x1="18" y1="6" x2="6" y2="18"></line></svg></button>

      </div>



      <!-- ================================================================

           ตั้งค่า Server

           ================================================================ -->

      <div class="settings-accordion-stack">



      <!-- ================================================================

           📶 1. สถานะการเชื่อมต่อ Wifi (Read-Only)

           ================================================================ -->

      <div class="settings-blue-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">📶 1. สถานะการเชื่อมต่อ Wifi</label>

          <div style="display:flex; align-items:center; gap:6px;">

            <span id="wifi-header-status-badge" style="font-size:10px; font-weight:800; padding:2px 8px; border-radius:10px; background:rgba(34,197,94,0.2); border:1px solid #22c55e; color:#4ade80;">เชื่อมต่อแล้ว</span>

            <span class="settings-group-arrow">▶</span>

          </div>

        </div>

        <div class="settings-group-body">

          <div style="background:rgba(2,6,23,0.7); border:1px solid rgba(56,189,248,0.3); border-radius:10px; padding:12px; display:flex; flex-direction:column; gap:10px;">

            <!-- SSID -->

            <div>

              <div style="font-size:11px; font-weight:700; color:#cbd5e1; margin-bottom:4px; display:flex; align-items:center; gap:5px;">

                <span>📡</span> SSID Wi-Fi บ้านที่กล่องเชื่อมต่อ:

              </div>

              <div style="background:#020617; border:1px solid #334155; border-radius:7px; padding:8px 12px; color:#38bdf8; font-weight:800; font-size:13px; font-family:monospace; display:flex; align-items:center; justify-content:space-between;">

                <span id="wifi-val-ssid">กำลังโหลด...</span>

                <span style="font-size:10px; color:#64748b; font-weight:700;">(Read-only)</span>

              </div>

            </div>



            <!-- IP Address -->

            <div>

              <div style="font-size:11px; font-weight:700; color:#cbd5e1; margin-bottom:4px; display:flex; align-items:center; gap:5px;">

                <span>📍</span> IP Address ที่กล่องได้รับ:

              </div>

              <div style="background:#020617; border:1px solid #334155; border-radius:7px; padding:8px 12px; color:#4ade80; font-weight:800; font-size:13px; font-family:monospace; display:flex; align-items:center; justify-content:space-between;">

                <span id="wifi-val-ip">กำลังโหลด...</span>

                <span style="font-size:10px; color:#64748b; font-weight:700;">(LAN IP)</span>

              </div>

            </div>



            <!-- ระดับความแรงสัญญาณ (ประเมินเป็น 3 ขีด ตามเงื่อนไข ไม่แสดงเป็น -dBm) -->

            <div>

              <div style="font-size:11px; font-weight:700; color:#cbd5e1; margin-bottom:4px; display:flex; align-items:center; gap:5px;">

                <span>📊</span> ระดับความแรงของสัญญาณ Wi-Fi:

              </div>

              <div style="background:#020617; border:1px solid #334155; border-radius:7px; padding:8px 12px; display:flex; align-items:center; justify-content:space-between; min-height:42px; box-sizing:border-box;">

                <div id="wifi-bars-wrap" style="display:flex; align-items:center; gap:5px; width:55%; max-width:220px; height:20px;">

                  <span id="wifi-bar-1" style="flex:1; height:100%; border-radius:1px; background:transparent;"></span>

                  <span id="wifi-bar-2" style="flex:1; height:100%; border-radius:1px; background:transparent;"></span>

                  <span id="wifi-bar-3" style="flex:1; height:100%; border-radius:1px; background:transparent;"></span>

                </div>

                <div id="wifi-val-quality" style="font-size:12.5px; font-weight:800; color:#ee972d; text-align:right; white-space:nowrap;">

                  (กำลังตรวจสอบ...)

                </div>

              </div>

            </div>

          </div>

        </div>

      </div>



      <!-- ================================================================

           ตั้งค่า Server

           ================================================================ -->

      <div class="settings-blue-group settings-local-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">🌐 2. ตั้งค่า Server</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">

          <!-- เลือกเชื่อมต่อ SERVER (Dropdown + Add + Delete) เหมือน Bookmark ใน TeamSpeak -->

          <div>

            <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:5px;">

              <span style="font-size:11px; color:#cbd5e1; font-weight:700;">📡 รายชื่อ SERVER (Bookmarks):</span>

              <span id="profile-count-badge" style="font-size:10.5px; color:#38bdf8; font-family:monospace; font-weight:700;">1 รายการ</span>

            </div>

            <div style="display:flex; gap:6px; align-items:center;">

              <select id="sel-connection-profile" class="form-select" onchange="onSelectProfile(this.value)" style="flex:1; font-weight:700; color:#38bdf8; background:#0f172a; border-color:#0284c7;">

                <!-- Populated dynamically with numbered servers: 1, 2, 3... -->

              </select>

              <button type="button" onclick="createNewProfile()" class="profile-btn-add" title="เพิ่ม Server Bookmark (+)">

                ➕

              </button>

              <button type="button" id="btn-del-profile" onclick="deleteCurrentProfile()" class="profile-btn-del" title="ลบ Server Bookmark ที่เลือก">

                🗑️

              </button>

            </div>

          </div>



          <!-- ชื่อ Server / บันทึกช่วยจำ -->

          <div class="form-group">

            <label class="form-label" style="font-size:11px; margin-bottom:2px;">🏷️ ตั้งชื่อเรียก Server (Bookmark Name)</label>

            <input type="text" id="input-profile-name" class="form-input" placeholder="เช่น Local, กล่องที่บ้าน, ลิ้งก์ภายนอก DDNS" oninput="onProfileFieldChange()">

          </div>



          <!-- ข้อมูล Server Host / Port -->

          <div>

            <div style="font-size:11px; color:#cbd5e1; font-weight:700; margin-bottom:4px;">

              🌐 ข้อมูล Server IP/Host และ Port:

            </div>

            <div style="display:flex; gap:8px; margin-bottom:4px; width:100%; box-sizing:border-box;">

              <input type="text" id="input-ddns-host" class="form-input" style="flex:1 1 0%; min-width:0;" placeholder="เช่น 192.168.1.245 หรือ mybox.ddns.net" oninput="onProfileFieldChange()">

              <input type="number" id="input-ddns-port" class="form-input" style="flex:0 0 85px; width:85px; min-width:0; text-align:center;" placeholder="80" value="80" oninput="onProfileFieldChange()">

            </div>

            <div style="font-size:10px; color:#94a3b8; line-height:1.35; margin-bottom:6px;">

              💡 เซิร์ฟเวอร์เริ่มต้นคือ <b>1. Local (192.168.1.245:80)</b> สำหรับวง LAN ภายในบ้าน | หากต้องการต่อจากนอกบ้าน ให้กด <b>➕</b> เพื่อเพิ่มเซิร์ฟเวอร์แบบ DDNS / Port Forwarding

            </div>

          </div>



          <div style="margin-bottom:8px; width:100%; box-sizing:border-box;">
            <label class="form-label" style="font-size:11px; color:#fbbf24; margin-bottom:4px; display:block;">🔐 รหัสความปลอดภัย (Security Code)</label>
            <div style="display:flex; gap:6px; width:100%; box-sizing:border-box;">
              <input type="password" id="input-server-sec-code" class="form-input" style="flex:1 1 0%; min-width:0;" autocomplete="off" placeholder="กรอกรหัสความปลอดภัย (ถ้ามี)" oninput="this.value=this.value.replace(/\s+/g,''); onProfileFieldChange()">
              <button type="button" onclick="const el=document.getElementById('input-server-sec-code'); el.type=(el.type==='password'?'text':'password');" class="btn-file-select" style="padding:0 10px; flex-shrink:0;" title="แสดง/ซ่อนรหัส">👁️</button>
            </div>
          </div>

          <!-- ปุ่มทดสอบการเชื่อมต่อ -->

          <div style="display:flex; gap:6px; width:100%; box-sizing:border-box;">

            <button type="button" id="btn-test-ddns" onclick="testDdnsInSettings()" class="btn-save" style="flex:1 1 0%; min-width:0; background:linear-gradient(135deg, #0284c7, #0369a1); font-size:12px; padding:7px 8px; white-space:nowrap; overflow:hidden; text-overflow:ellipsis;">

              ⚡ ทดสอบการเชื่อมต่อ

            </button>

            <button type="button" onclick="copyRemoteUrl()" class="btn-file-select" style="padding:7px 10px; font-size:11px; white-space:nowrap; flex-shrink:0;" title="คัดลอก URL เซิร์ฟเวอร์">

              📋 คัดลอก

            </button>

            <button type="button" onclick="testRemoteUrl()" class="btn-preview-tone" style="padding:7px 10px; font-size:11px; white-space:nowrap; flex-shrink:0;" title="เปิดดูในเบราว์เซอร์">

              🔗 เปิดดู

            </button>

          </div>

          <div id="ddns-test-result" style="display:none; font-size:11px; padding:8px 10px; border-radius:6px; line-height:1.4;"></div>



          <!-- โหมดการเชื่อมต่อ (Connection Mode: AUTO / MANUAL) -->

          <div class="form-group" style="padding-top:6px; border-top:1px dashed rgba(14,165,233,0.25);">

            <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:4px;">

              <label class="form-label" style="font-size:11px; font-weight:700; color:#38bdf8; margin:0;">

                🔌 วิธีการเชื่อมต่อ (Connection):

              </label>

              <span id="conn-mode-badge" style="font-size:10px; padding:1px 6px; border-radius:8px; font-weight:700; background:#334155; color:#94a3b8;">MANUAL</span>

            </div>

            <select id="sel-connection-mode" class="form-select" onchange="onConnectionModeChange(this.value)" style="font-weight:700;">

              <option value="MANUAL">🖐️ MANUAL (เชื่อมต่อเอง - รอเข้าสู่ระบบที่หน้าปกติ)</option>

              <option value="AUTO">🚀 AUTO (เชื่อมต่อ & Login อัตโนมัติเมื่อเปิดแอป)</option>

            </select>

            <div id="conn-mode-hint" class="form-sub" style="margin-top:4px; line-height:1.4; color:#94a3b8;"></div>

          </div>

        </div>

      </div>



      <!-- ================================================================

           ตั้งค่า User

           ================================================================ -->

      <div class="settings-blue-group settings-local-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">👤 3. ตั้งค่า User</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">

          <div class="form-group">

            <label class="form-label" style="font-size:11px; margin-bottom:3px;">

              👤 User / นามเรียกขานที่จะให้แสดงเมื่อ Login (Callsign):

            </label>

            <input type="text" id="input-settings-callsign" class="form-input" placeholder="เช่น ANDROID หรือ HS1ABC" maxlength="15" autocomplete="off" oninput="onUserFieldChange()">

          </div>

        </div>

      </div>



      <!-- ================================================================

           ตั้งค่าคีย์ PTT & เสียงคีย์ (Set Key)

           ================================================================ -->

      <div class="settings-blue-group settings-local-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">🎙️ 4. ตั้งค่าคีย์ PTT & เสียงคีย์ (Set Key)</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">

          <!-- ตั้งค่าปุ่มกด PTT นอกจอ (Hardware / Media Key) -->

          <div class="ptt-key-card" style="margin-top:0; border:none; background:rgba(2,6,23,0.6); padding:8px;">

            <div style="display:flex; justify-content:space-between; align-items:center;">

              <label class="form-label" style="margin:0; font-size:11.5px; font-weight:700; color:#cbd5e1;">🔘 ตั้งค่าปุ่มกด PTT</label>

              <div style="display:flex; align-items:center; gap:6px;">

                <span style="font-size:10px; color:#94a3b8;">เปิดใช้งาน:</span>

                <input type="checkbox" id="chk-hw-ptt" checked style="width:16px; height:16px; accent-color:#38bdf8;">

              </div>

            </div>



            <div class="ptt-key-display" style="margin:8px 0;">

              <div>

                <div style="font-size:10px; color:#94a3b8;">ปุ่มที่ใช้งานในปัจจุบัน:</div>

                <div id="current-key-label" style="font-size:12px; font-weight:800; color:#f8fafc; margin-top:2px;">

                  ปุ่มลดเสียง (Volume Down)

                </div>

              </div>

              <span id="current-key-badge" class="ptt-key-badge">AudioVolumeDown</span>

            </div>



            <div class="key-actions-row">

              <button type="button" id="btn-capture-key" onclick="toggleKeyCapture()" class="btn-capture-key" style="flex:1;">

                <span id="capture-btn-icon">⌨️</span>

                <span id="capture-btn-text">กดเพื่อตรวจจับปุ่มใหม่ (Learn Key)</span>

              </button>

              <button type="button" onclick="resetPttKeyToDefault()" class="btn-reset-key" title="คืนค่าเป็นปุ่มลดเสียง Volume Down">

                🔄 คืนค่าเริ่มต้น

              </button>

            </div>



            <div id="capture-hint-box" style="display:none; font-size:11px; color:#fbbf24; background:rgba(120,53,15,0.4); border:1px solid #d97706; border-radius:6px; padding:6px 10px; text-align:center; margin-top:6px;">

              ⚡ <b>กำลังรอรับค่า...</b> กรุณากดปุ่มที่ต้องการ (เช่น ปุ่มลดเสียง, เพิ่มเสียง, ปุ่มหูฟัง หรือปุ่มคีย์บอร์ด)

            </div>



            <!-- Screen-off PTT info & status for Android -->

            <div id="screen-off-ptt-box" style="display:none; margin-top:8px; padding:8px 10px; background:rgba(15,23,42,0.7); border:1px solid rgba(56,189,248,0.2); border-radius:6px;">

              <div style="display:flex; justify-content:space-between; align-items:center;">

                <div style="font-size:11px; font-weight:700; color:#38bdf8; display:flex; align-items:center; gap:5px;">

                  <span>📱</span>

                  <span>กดคีย์ขณะดับหน้าจอ</span>

                </div>

                <div style="display:flex; align-items:center; gap:6px;">

                  <button type="button" id="btn-open-accessibility" onclick="if(window.NativeBridge&&window.NativeBridge.openAccessibilitySettings){window.NativeBridge.openAccessibilitySettings();}" style="display:none; white-space:nowrap; font-size:10px; font-weight:700; color:#0284c7; background:#e0f2fe; border:none; border-radius:4px; padding:2px 7px; cursor:pointer;">

                    ⚙️ เปิดสิทธิ์

                  </button>

                  <span id="accessibility-status-badge" style="font-size:9.5px; padding:2px 6px; border-radius:4px; font-weight:700; background:rgba(100,116,139,0.3); color:#94a3b8;">

                    ตรวจสอบ...

                  </span>

                </div>

              </div>

            </div>

          </div>



          <!-- เสียงต้นคีย์ (PTT Start Tone) -->

          <div class="tone-card" style="margin-top:2px; border:none; background:rgba(2,6,23,0.6); padding:8px;">

            <label class="form-label" style="display:flex; justify-content:space-between; align-items:center; font-size:11.5px; font-weight:700; color:#cbd5e1; margin-bottom:4px;">

              <span>🔊 เสียงต้นคีย์ (PTT Start Tone):</span>

            </label>

            <div class="tone-select-row">

              <select id="sel-start-tone" class="form-select" onchange="onStartToneChange()">

                <option value="zello_start">Zello Double Chirp (ค่าเริ่มต้น)</option>

                <option value="motorola_beep">Motorola Radio Beep</option>

                <option value="police_chime">High Chirp Tone</option>

                <option value="custom">📁 ใช้ไฟล์เสียงภายนอก (.wav / .mp3)</option>

                <option value="none">ปิดเสียง (Mute)</option>

              </select>

              <button type="button" onclick="playStartFx(document.getElementById('sel-start-tone') ? document.getElementById('sel-start-tone').value : pttStartTone)" class="btn-preview-tone">

                ▶️ ฟังต้นคีย์

              </button>

            </div>



            <div id="start-upload-box" class="custom-upload-box">

              <input type="file" id="file-start-input" accept="audio/*" onchange="handleAudioUpload('start', this)" style="display:none;">

              <button type="button" onclick="document.getElementById('file-start-input').click()" class="btn-file-select">

                📂 นำเข้าไฟล์...

              </button>

              <span id="start-file-name" class="file-status-label">ยังไม่ได้เลือกไฟล์</span>

            </div>

          </div>



          <!-- เสียงท้ายคีย์ (Roger Beep / Squelch Tail) -->

          <div class="tone-card" style="margin-top:2px; border:none; background:rgba(2,6,23,0.6); padding:8px;">

            <label class="form-label" style="display:flex; justify-content:space-between; align-items:center; font-size:11.5px; font-weight:700; color:#cbd5e1; margin-bottom:4px;">

              <span>🔊 เสียงท้ายคีย์ (Roger Beep / Squelch Tail):</span>

            </label>

            <div class="tone-select-row">

              <select id="sel-end-tone" class="form-select" onchange="onEndToneChange()">

                <option value="squelch_tail">Squelch Tail ตัดสัญญาณ (ช่าก...)</option>

                <option value="zello_end">Zello Roger Beep</option>

                <option value="motorola_end">Motorola Quindar Tone</option>

                <option value="short_beep">Short Beep เบาๆ</option>

                <option value="custom">📁 ใช้ไฟล์เสียงภายนอก (.wav / .mp3)</option>

                <option value="none">ปิดเสียง (Mute)</option>

              </select>

              <button type="button" onclick="playEndFx(document.getElementById('sel-end-tone') ? document.getElementById('sel-end-tone').value : pttEndTone)" class="btn-preview-tone">

                ▶️ ฟังท้ายคีย์

              </button>

            </div>



            <div id="end-upload-box" class="custom-upload-box">

              <input type="file" id="file-end-input" accept="audio/*" onchange="handleAudioUpload('end', this)" style="display:none;">

              <button type="button" onclick="document.getElementById('file-end-input').click()" class="btn-file-select">

                📂 นำเข้าไฟล์...

              </button>

              <span id="end-file-name" class="file-status-label">ยังไม่ได้เลือกไฟล์</span>

            </div>

          </div>

        </div>

      </div>



      <!-- ================================================================

           ⏱️ ตั้งค่า TOT (จำกัดเวลาส่ง PTT)

           ================================================================ -->

      <div class="settings-blue-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">⏱️ 5. ตั้งค่า TOT (จำกัดเวลาส่ง PTT)</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">

          <div class="form-group" style="margin-bottom:0;">

            <label class="form-label">⏱️ ระยะเวลาตัดคีย์อัตโนมัติ (Time-Out Timer)</label>

            <select id="sel-ptt-tot" class="form-input" onchange="onTotSettingChange()">

              <option value="0">ปิดใช้งาน (ไม่จำกัดเวลา)</option>

              <option value="30">30 วินาที</option>

              <option value="60">1 นาที</option>

              <option value="120" selected>2 นาที (ค่าเริ่มต้น)</option>

              <option value="180">3 นาที</option>

              <option value="300">5 นาที</option>

              <option value="600">10 นาที</option>

            </select>

          </div>

        </div>

      </div>

      <!-- ================================================================

           ตั้งค่าระดับความดังเสียง (Audio Gain)

           ================================================================ -->

      <div class="settings-blue-group settings-local-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">🎚️ 6. ตั้งค่าระดับความดังเสียง (Audio Gain)</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">
          <!-- กลุ่มที่ 1: ภาคส่ง TX (เสียงไมค์เมื่อกด PTT ออกอากาศ) -->
          <div style="border:1px solid rgba(56,189,248,0.28); border-radius:8px; padding:8px; background:rgba(15,23,42,0.45); display:flex; flex-direction:column; gap:6px;">
            <div style="font-size:11px; font-weight:800; color:#38bdf8; letter-spacing:0.3px; display:flex; align-items:center; gap:5px; padding-bottom:2px; border-bottom:1px solid rgba(56,189,248,0.18);">
              <span>🎙️</span>
              <span>ภาคส่งออกอากาศ (TX — เสียงไมค์เมื่อกด PTT)</span>
            </div>

            <!-- กล่องเกนไมค์ TX -->
            <div class="tone-card" style="margin-top:0; border:none; background:rgba(2,6,23,0.6); padding:8px;">
              <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:4px;">
                <label class="form-label" style="font-size:11.5px; font-weight:700; color:#cbd5e1; margin:0;">
                  เกนเร่งเสียงไมโครโฟน (Mic Gain):
                </label>
                <span id="mic-gain-badge" style="font-size:10px; font-weight:800; color:#38bdf8; background:rgba(2,132,199,0.25); border:1px solid #0284c7; padding:1px 6px; border-radius:4px;">
                  200% (+6.0dB)
                </span>
              </div>
              <select id="sel-mic-gain" class="form-select" onchange="onAudioGainChange()">
                <option value="1.0" selected>100% (ค่าเดิม - ไม่ขยายสัญญาณ)</option>
                <option value="1.5">150% (+3.5 dB ชัดขึ้น)</option>
                <option value="2.0">200% (+6.0 dB แนะนำสำหรับมือถือ)</option>
                <option value="2.5">250% (+8.0 dB ดังชัดเจน)</option>
                <option value="3.0">300% (+9.5 dB ดังพิเศษ)</option>
              </select>
              <div style="font-size:9.5px; color:#94a3b8; margin-top:3px;">
                * ขยายสัญญาณเสียงไมค์สดก่อนส่งเข้า Server พร้อม Soft-Limiter ป้องกันเสียงแตกพร่า
              </div>
            </div>

            <!-- กล่องตัวกรองเสียงรบกวนรอบข้างภาคส่ง (TX Noise Filter & Gate) -->
            <div style="padding:8px 10px; background:rgba(2,6,23,0.6); border-radius:6px; display:flex; justify-content:space-between; align-items:center; gap:8px;">
              <div>
                <div style="font-size:11.5px; font-weight:700; color:#cbd5e1; display:flex; align-items:center; gap:5px;">
                  <span>🔇</span>
                  <span>ตัวกรองเสียงรบกวนรอบข้าง (TX Noise Gate & Filter)</span>
                </div>
                <div style="font-size:9.5px; color:#94a3b8; margin-top:2px;">
                  ตัดเสียงลม/พัดลม/เสียงรบกวนรอบข้างบนมือถือ Android ก่อนส่งออกอากาศ
                </div>
              </div>
              <input type="checkbox" id="chk-tx-noise-filter" checked onchange="onAudioGainChange()" style="width:17px; height:17px; accent-color:#38bdf8; cursor:pointer; flex-shrink:0;">
            </div>

            <!-- กล่อง AGC & Hardware Noise Suppressor -->
            <div style="padding:8px 10px; background:rgba(2,6,23,0.6); border-radius:6px; display:flex; justify-content:space-between; align-items:center; gap:8px;">
              <div>
                <div style="font-size:11.5px; font-weight:700; color:#cbd5e1; display:flex; align-items:center; gap:5px;">
                  <span>🎛️</span>
                  <span>คุมระดับเสียงไมค์อัตโนมัติ (AGC & Hardware NS)</span>
                </div>
                <div style="font-size:9.5px; color:#94a3b8; margin-top:2px;">
                  เปิดชิปประมวลผล Android ดึงเสียงพูดเบาให้ชัด และลดเสียงซ่าจากไมค์
                </div>
              </div>
              <input type="checkbox" id="chk-audio-agc" checked onchange="onAudioGainChange()" style="width:17px; height:17px; accent-color:#38bdf8; cursor:pointer; flex-shrink:0;">
            </div>
          </div>

          <!-- กลุ่มที่ 2: ภาครับ RX (เสียงที่รับจากวิทยุสื่อสาร) -->
          <div style="margin-top:8px; border:1px solid rgba(16,185,129,0.28); border-radius:8px; padding:8px; background:rgba(15,23,42,0.45); display:flex; flex-direction:column; gap:6px;">
            <div style="font-size:11px; font-weight:800; color:#34d399; letter-spacing:0.3px; display:flex; align-items:center; gap:5px; padding-bottom:2px; border-bottom:1px solid rgba(16,185,129,0.18);">
              <span>🔊</span>
              <span>ภาครับจากวิทยุสื่อสาร (RX — เสียงออกลำโพง/หูฟัง)</span>
            </div>

            <!-- กล่องเกนลำโพง RX -->
            <div class="tone-card" style="margin-top:0; border:none; background:rgba(2,6,23,0.6); padding:8px;">
              <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:4px;">
                <label class="form-label" style="font-size:11.5px; font-weight:700; color:#cbd5e1; margin:0;">
                  เกนเร่งเสียงลำโพง (Speaker Boost):
                </label>
                <span id="speaker-gain-badge" style="font-size:10px; font-weight:800; color:#34d399; background:rgba(16,185,129,0.2); border:1px solid #10b981; padding:1px 6px; border-radius:4px;">
                  150% (+3.5dB)
                </span>
              </div>
              <select id="sel-speaker-gain" class="form-select" onchange="onAudioGainChange()">
                <option value="1.0">100% (ค่าเดิม)</option>
                <option value="1.25">125% (+2.0 dB)</option>
                <option value="1.5" selected>150% (+3.5 dB แนะนำ)</option>
                <option value="2.0">200% (+6.0 dB ดังพิเศษ)</option>
                <option value="2.5">250% (+8.0 dB ดังมาก)</option>
                <option value="3.0">300% (+9.5 dB พื้นที่เสียงดัง)</option>
                <option value="4.0">400% (+12.0 dB ดังพิเศษสุด)</option>
                <option value="5.0">500% (+14.0 dB สูงสุด)</option>
              </select>
              <div style="font-size:9.5px; color:#94a3b8; margin-top:3px;">
                * ขยายสัญญาณเสียงก่อนขับออกลำโพงมือถือ
              </div>
            </div>

            <!-- ทริคแนะนำระดับเสียงมือถือ -->
            <div style="padding:6px 10px; background:rgba(245,158,11,0.12); border:1px solid rgba(245,158,11,0.3); border-radius:6px; font-size:10px; color:#fbbf24; line-height:1.4;">
              💡 <b>คำแนะนำ:</b> เสียงวิทยุจะขับออกทาง <u>ระดับเสียงสื่อ (Media Volume)</u> ของโทรศัพท์ แนะนำกดปุ่มเพิ่มเสียงที่ตัวเครื่องให้ได้ 80%–100% เพื่อพลังเสียงที่ดังชัดเจนที่สุด
            </div>
          </div>

        </div>

      </div>



      <!-- ================================================================

           🎛️ ตั้งค่าโทนเสียงภาครับภาคส่ง (3-Band Graphic EQ)

           ================================================================ -->

      <div class="settings-blue-group settings-local-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">🎛️ 7. ตั้งค่าโทนเสียงภาครับภาคส่ง (3-Band Slider EQ)</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">



          <!-- ================= 📻 ฝั่งรับ RX ================= -->

          <div class="tone-card" style="margin-top:0; border:1px solid #1e293b; background:rgba(2,6,23,0.7); padding:10px; border-radius:8px;">

            <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:8px;">

              <label class="form-label" style="font-size:12px; font-weight:700; color:#38bdf8; margin:0; display:flex; align-items:center; gap:5px;">

                <span>📻</span> <span>ฝั่งรับจากวิทยุสื่อสาร (Radio RX 3-Band EQ)</span>

              </label>

              <div style="display:flex; align-items:center; gap:6px;">

                <span id="rx-eq-badge" style="font-size:9.5px; font-weight:800; color:#38bdf8; background:rgba(2,132,199,0.2); border:1px solid #0284c7; padding:2px 7px; border-radius:4px;">

                  เสียงใส คมชัด

                </span>

                <button type="button" onclick="resetRxEqFlat()" style="font-size:9.5px; font-weight:700; color:#94a3b8; background:#0f172a; border:1px solid #334155; padding:2px 6px; border-radius:4px; cursor:pointer;" title="รีเซ็ตเป็น 0 dB ทั้งหมด">

                  🔄 Flat 0dB

                </button>

              </div>

            </div>



            <!-- โหมดพรีเซ็ต RX -->

            <div style="margin-bottom:8px;">

              <div style="font-size:10px; font-weight:600; color:#cbd5e1; margin-bottom:3px;">โหมดสำเร็จรูป (RX Preset):</div>

              <select id="sel-rx-eq-preset" class="form-select" onchange="onRxEqPresetChange()" style="font-size:11px; padding:5px 8px;">

                <option value="crisp" selected>🎙️ เสียงใส คมชัด (ตัดอู้ + ดึงเสียงพยัญชนะ) [แนะนำ]</option>

                <option value="flat">📻 มาตรฐานวิทยุ Flat (0 dB - ไม่ปรุงแต่ง)</option>

                <option value="warm">🔉 นุ่มฟังสบาย + ลดเสียงซ่า (Warm &amp; De-Hiss)</option>

                <option value="vocal">🔊 เน้นเสียงพูดพุ่งชัดเจน (Vocal Boost)</option>

                <option value="custom">⚙️ กำหนดเอง (Custom Slider)</option>

              </select>

            </div>



            <!-- สไลด์บาร์ 3 แถบ RX -->

            <div style="background:rgba(15,23,42,0.7); padding:8px 10px; border-radius:6px; border:1px solid #1e293b; display:flex; flex-direction:column; gap:8px;">

              <!-- แถบ 1: Bass -->

              <div>

                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:2px;">

                  <span style="font-size:10.5px; font-weight:600; color:#cbd5e1; display:flex; align-items:center; gap:4px;">

                    <span>🔉</span> <span>BASS (ทุ้ม &lt;350Hz - ลดเสียงอู้/ลม):</span>

                  </span>

                  <span id="rx-bass-val" style="font-size:10.5px; font-weight:800; color:#38bdf8; min-width:44px; text-align:right;">-4 dB</span>

                </div>

                <div style="display:flex; align-items:center; gap:8px;">

                  <span style="font-size:9px; color:#64748b; width:28px;">-10dB</span>

                  <input type="range" id="slider-rx-bass" min="-10" max="10" step="1" value="-4" oninput="onRxEqSliderChange()" style="flex:1; accent-color:#38bdf8; cursor:pointer;">

                  <span style="font-size:9px; color:#64748b; width:28px; text-align:right;">+10dB</span>

                </div>

              </div>



              <!-- แถบ 2: Mid -->

              <div>

                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:2px;">

                  <span style="font-size:10.5px; font-weight:600; color:#cbd5e1; display:flex; align-items:center; gap:4px;">

                    <span>🎙️</span> <span>MID (กลาง 1.5kHz - เนื้อเสียงพูดมนุษย์):</span>

                  </span>

                  <span id="rx-mid-val" style="font-size:10.5px; font-weight:800; color:#38bdf8; min-width:44px; text-align:right;">+2 dB</span>

                </div>

                <div style="display:flex; align-items:center; gap:8px;">

                  <span style="font-size:9px; color:#64748b; width:28px;">-10dB</span>

                  <input type="range" id="slider-rx-mid" min="-10" max="10" step="1" value="2" oninput="onRxEqSliderChange()" style="flex:1; accent-color:#38bdf8; cursor:pointer;">

                  <span style="font-size:9px; color:#64748b; width:28px; text-align:right;">+10dB</span>

                </div>

              </div>



              <!-- แถบ 3: Treble -->

              <div>

                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:2px;">

                  <span style="font-size:10.5px; font-weight:600; color:#cbd5e1; display:flex; align-items:center; gap:4px;">

                    <span>⚡</span> <span>TREBLE (แหลม &gt;3kHz - ความใสคมกริบ):</span>

                  </span>

                  <span id="rx-treble-val" style="font-size:10.5px; font-weight:800; color:#38bdf8; min-width:44px; text-align:right;">+4 dB</span>

                </div>

                <div style="display:flex; align-items:center; gap:8px;">

                  <span style="font-size:9px; color:#64748b; width:28px;">-10dB</span>

                  <input type="range" id="slider-rx-treble" min="-10" max="10" step="1" value="4" oninput="onRxEqSliderChange()" style="flex:1; accent-color:#38bdf8; cursor:pointer;">

                  <span style="font-size:9px; color:#64748b; width:28px; text-align:right;">+10dB</span>

                </div>

              </div>

            </div>

          </div>



          <!-- ================= 🎙️ ฝั่งส่ง TX ================= -->

          <div class="tone-card" style="margin-top:6px; border:1px solid #1e293b; background:rgba(2,6,23,0.7); padding:10px; border-radius:8px;">

            <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:8px;">

              <label class="form-label" style="font-size:12px; font-weight:700; color:#34d399; margin:0; display:flex; align-items:center; gap:5px;">

                <span>🎙️</span> <span>ฝั่งส่งออกไปวิทยุสื่อสาร (Radio TX 3-Band EQ)</span>

              </label>

              <div style="display:flex; align-items:center; gap:6px;">

                <span id="tx-eq-badge" style="font-size:9.5px; font-weight:800; color:#34d399; background:rgba(16,185,129,0.2); border:1px solid #10b981; padding:2px 7px; border-radius:4px;">

                  วิทยุคมชัด พุ่ง

                </span>

                <button type="button" onclick="resetTxEqFlat()" style="font-size:9.5px; font-weight:700; color:#94a3b8; background:#0f172a; border:1px solid #334155; padding:2px 6px; border-radius:4px; cursor:pointer;" title="รีเซ็ตเป็น 0 dB ทั้งหมด">

                  🔄 Flat 0dB

                </button>

              </div>

            </div>



            <!-- โหมดพรีเซ็ต TX -->

            <div style="margin-bottom:8px;">

              <div style="font-size:10px; font-weight:600; color:#cbd5e1; margin-bottom:3px;">โหมดสำเร็จรูป (TX Preset):</div>

              <select id="sel-tx-eq-preset" class="form-select" onchange="onTxEqPresetChange()" style="font-size:11px; padding:5px 8px;">

                <option value="punchy" selected>🚀 วิทยุคมชัด พุ่ง (Punchy Radio Voice) [แนะนำ]</option>

                <option value="natural">🗣️ เสียงพูดธรรมชาติ นุ่มนวล (Natural Voice)</option>

                <option value="windcut">💨 ตัดเสียงลม &amp; เสียงกระแทกไมค์หนัก (Heavy Wind Cut)</option>

                <option value="flat">📻 มาตรฐาน Flat (0 dB - ไม่ปรุงแต่ง)</option>

                <option value="custom">⚙️ กำหนดเอง (Custom Slider)</option>

              </select>

            </div>



            <!-- สไลด์บาร์ 3 แถบ TX -->

            <div style="background:rgba(15,23,42,0.7); padding:8px 10px; border-radius:6px; border:1px solid #1e293b; display:flex; flex-direction:column; gap:8px;">

              <!-- แถบ 1: Bass -->

              <div>

                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:2px;">

                  <span style="font-size:10.5px; font-weight:600; color:#cbd5e1; display:flex; align-items:center; gap:4px;">

                    <span>🔉</span> <span>BASS (ทุ้ม &lt;350Hz - ตัดลม/เสียงกระแทก):</span>

                  </span>

                  <span id="tx-bass-val" style="font-size:10.5px; font-weight:800; color:#34d399; min-width:44px; text-align:right;">-5 dB</span>

                </div>

                <div style="display:flex; align-items:center; gap:8px;">

                  <span style="font-size:9px; color:#64748b; width:28px;">-10dB</span>

                  <input type="range" id="slider-tx-bass" min="-10" max="10" step="1" value="-5" oninput="onTxEqSliderChange()" style="flex:1; accent-color:#34d399; cursor:pointer;">

                  <span style="font-size:9px; color:#64748b; width:28px; text-align:right;">+10dB</span>

                </div>

              </div>



              <!-- แถบ 2: Mid -->

              <div>

                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:2px;">

                  <span style="font-size:10.5px; font-weight:600; color:#cbd5e1; display:flex; align-items:center; gap:4px;">

                    <span>🎙️</span> <span>MID (กลาง 1.5kHz - เสียงพูดเด่น ทะลุคลื่น):</span>

                  </span>

                  <span id="tx-mid-val" style="font-size:10.5px; font-weight:800; color:#34d399; min-width:44px; text-align:right;">+3 dB</span>

                </div>

                <div style="display:flex; align-items:center; gap:8px;">

                  <span style="font-size:9px; color:#64748b; width:28px;">-10dB</span>

                  <input type="range" id="slider-tx-mid" min="-10" max="10" step="1" value="3" oninput="onTxEqSliderChange()" style="flex:1; accent-color:#34d399; cursor:pointer;">

                  <span style="font-size:9px; color:#64748b; width:28px; text-align:right;">+10dB</span>

                </div>

              </div>



              <!-- แถบ 3: Treble -->

              <div>

                <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:2px;">

                  <span style="font-size:10.5px; font-weight:600; color:#cbd5e1; display:flex; align-items:center; gap:4px;">

                    <span>⚡</span> <span>TREBLE (แหลม &gt;3kHz - ความคมชัดพยัญชนะ):</span>

                  </span>

                  <span id="tx-treble-val" style="font-size:10.5px; font-weight:800; color:#34d399; min-width:44px; text-align:right;">+4 dB</span>

                </div>

                <div style="display:flex; align-items:center; gap:8px;">

                  <span style="font-size:9px; color:#64748b; width:28px;">-10dB</span>

                  <input type="range" id="slider-tx-treble" min="-10" max="10" step="1" value="4" oninput="onTxEqSliderChange()" style="flex:1; accent-color:#34d399; cursor:pointer;">

                  <span style="font-size:9px; color:#64748b; width:28px; text-align:right;">+10dB</span>

                </div>

              </div>



              <!-- Soft Limiter Switch -->

              <div style="display:flex; justify-content:space-between; align-items:center; padding-top:4px; border-top:1px dashed #334155;">

                <div>

                  <div style="font-size:10.5px; font-weight:600; color:#cbd5e1;">ระบบ Soft-Limiter ป้องกันเสียงแตก:</div>

                  <div style="font-size:9px; color:#94a3b8;">ป้องกัน Over-modulation เสียงคลิปแตกเมื่อพูดเสียงดัง</div>

                </div>

                <input type="checkbox" id="chk-tx-limiter" checked onchange="onTxEqSliderChange()" style="width:16px; height:16px; accent-color:#34d399; cursor:pointer;">

              </div>

            </div>

          </div>



          <!-- ทริคแนะนำ -->

          <div style="margin-top:6px; padding:6px 10px; background:rgba(56,189,248,0.1); border:1px solid rgba(56,189,248,0.25); border-radius:6px; font-size:9.5px; color:#7dd3fc; line-height:1.4;">

            💡 <b>ระบบสไลด์บาร์ 3-Band DSP Real-time:</b><br>

            ลากแถบสไลเดอร์เพื่อจูนเสียงทุ้ม/กลาง/แหลม ได้ทันทีแบบสดๆ พร้อมปุ่มลัดรีเซ็ต <b>Flat 0dB</b> และบันทึกค่าลงกล่อง KCLINK RSC-1 อัตโนมัติ

          </div>

        </div>

      </div>



      <!-- ================================================================

           ⏱️ ตั้งค่าเวลาปล่อยคีย์ (Release Delay) & ความไว VOX

           ================================================================ -->

      <div class="settings-blue-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">⏱️ 8. ตั้งค่าเวลาปล่อยคีย์ (Release Delay)</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">

          <!-- REAL-TIME ESP32 AUDIO SIGNAL MONITOR (DIAGNOSTIC) -->

          <div id="audio-diag-card" class="audio-diag-card" style="margin-top:0; margin-bottom:8px;">

            <div class="audio-diag-header">

              <span class="audio-diag-title">

                <span class="diag-dot" id="diag-vox-dot"></span>

                ระดับสัญญาณเสียง (Live Input)

              </span>

              <span id="diag-vox-status" class="diag-vox-badge standby">(STANDBY)</span>

            </div>



            <!-- Meter Bar with Threshold marker -->

            <div class="audio-meter-container" title="แถบระดับเสียงจริงและเส้นสีเหลืองคือเกณฑ์ VOX">

              <div id="diag-meter-bar" class="audio-meter-bar"></div>

              <div id="diag-thresh-line" class="audio-meter-thresh-marker" style="left: 30%;"></div>

            </div>



            <!-- Live Waveform Canvas -->

            <canvas id="diag-waveform-canvas" class="diag-waveform-canvas" width="340" height="48"></canvas>



            <!-- Numeric Metrics -->

            <div class="audio-diag-metrics">

              <div class="metric-item">

                <span class="metric-lbl">RMS:</span>

                <span id="diag-val-rms" class="metric-val">0</span>

              </div>

              <div class="metric-item">

                <span class="metric-lbl">Peak:</span>

                <span id="diag-val-peak" class="metric-val">0</span>

              </div>

              <div class="metric-item">

                <span class="metric-lbl">เกณฑ์ VOX:</span>

                <span id="diag-val-thresh" class="metric-val">--</span>

              </div>

            </div>

          </div>



          <!-- การปล่อยคีย์รับเมื่อหมดเสียง (Release Delay) -->

          <div class="tone-card" style="margin-top:0; border:none; background:rgba(2,6,23,0.6); padding:8px;">

            <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:4px;">

              <label class="form-label" style="font-size:11.5px; font-weight:700; color:#cbd5e1; margin:0;">

                ⏱️ ตั้งค่าเวลาปล่อยคีย์ :

              </label>

              <span id="vox-hang-badge" style="font-size:10px; font-weight:800; color:#34d399; background:rgba(16,185,129,0.2); border:1px solid #10b981; padding:1px 6px; border-radius:4px;">

                ตัดไวทันที (200ms)

              </span>

            </div>

            <select id="sel-vox-hang" class="form-select" onchange="onVoxSensChange()">

              <option value="100">ตัดทันที ฉับไว (100 ms - ไม่หน่วงคีย์)</option>

              <option value="200" selected>ตัดไวทันใจ (200 ms - ดับทันทีเมื่อหมดเสียง แนะนำ)</option>

              <option value="350">ปานกลาง (350 ms - หน่วงสั้นๆ)</option>

              <option value="600">นุ่มนวล (600 ms - เผื่อพูดเว้นวรรคยาว)</option>

              <option value="1000">หน่วงยาว (1,000 ms - สำหรับสถานีสนทนาเนิบช้า)</option>

            </select>

            <div style="font-size:9.5px; color:#94a3b8; margin-top:3px;">

              * ควบคุมความเร็วในการปลดสถานะ BUSY หลังจากหมดเสียงคู่สถานี

            </div>

          </div>



          <!-- ความไวตรวจจับเสียงวิทยุ (VOX Squelch) -->

          <div class="tone-card" style="margin-top:6px; border:none; background:rgba(2,6,23,0.6); padding:8px;">

            <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:4px;">

              <label class="form-label" style="font-size:11.5px; font-weight:700; color:#cbd5e1; margin:0;">

                📻 ตั้งค่าความไวตรวจจับเสียงวิทยุ :

              </label>

              <span id="vox-sens-badge" style="font-size:10px; font-weight:800; color:#38bdf8; background:rgba(2,132,199,0.25); border:1px solid #0284c7; padding:1px 6px; border-radius:4px;">

                ไวมาก (200)

              </span>

            </div>

            <select id="sel-vox-sens" class="form-select" onchange="onVoxSensChange()">

              <option value="60">ไวสูงสุดพิเศษ (เกณฑ์ 60 - สัญญาณอ่อนมาก / เสียงเบามาก)</option>

              <option value="80">ไวสูงมาก (เกณฑ์ 80 - แนะนำสำหรับ Noise 8-35)</option>

              <option value="100">ไวสูง (เกณฑ์ 100 - รับเสียงอ่อนต่อเนื่อง ไม่สะดุด)</option>

              <option value="120">ไวดีมาก (เกณฑ์ 120 - สัญญาณเบานุ่มนวล)</option>

              <option value="150">ไว (เกณฑ์ 150 - เสียงปานกลาง-เบา)</option>

              <option value="200" selected>ปานกลาง (เกณฑ์ 200 - มาตรฐานเดิม)</option>

              <option value="250">ปกติ (เกณฑ์ 250 - สำหรับเสียงดังปานกลาง)</option>

              <option value="350">ลดเสียงกวน (เกณฑ์ 350 - ป้องกันสัญญาณรบกวน)</option>

              <option value="500">ทนเสียงกวน (เกณฑ์ 500 - กรณีเร่ง Volume วิทยุสูง)</option>

            </select>

            <div style="font-size:9.5px; color:#94a3b8; margin-top:3px;">

              * ปรับความไวการดึงคีย์รับเมื่อมีเสียงวิทยุเข้ามา

            </div>

          </div>

        </div>

      </div>



      <!-- ================================================================

           📷 ตั้งค่าการแสดงผลหน้าจอจริง (Real Screen Camera ROI Calibration)

           ================================================================ -->

      <div class="settings-blue-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">📷 9. ตั้งค่าการแสดงผลหน้าจอจริง</label>

          <div style="display:flex; align-items:center; gap:6px;">

            <span id="settings-cam-lock-badge" style="font-size:9.5px; font-weight:800; padding:2px 7px; border-radius:8px; background:rgba(22,163,74,0.25); border:1px solid #22c55e; color:#4ade80;">🔒 LOCKED</span>

            <span class="settings-group-arrow">▶</span>

          </div>

        </div>

        <div class="settings-group-body">

          <div style="background:rgba(2,6,23,0.75); border:1px solid rgba(34,197,94,0.35); border-radius:10px; padding:10px; display:flex; flex-direction:column; gap:8px;">

            <!-- แถบปุ่มเปิดกล้องและกลับด้านภาพ -->

            <div style="display:flex; gap:6px; align-items:center;">

              <button type="button" id="btn-settings-cam-stream" onclick="toggleSettingsCamStream()" style="flex:1; background:linear-gradient(135deg, #059669, #047857); color:#ffffff; border:1px solid #10b981; border-radius:7px; padding:8px 10px; font-size:11.5px; font-weight:800; cursor:pointer; display:flex; align-items:center; justify-content:center; gap:5px;">

                <span>📷 เปิดกล้องเพื่อตั้งค่ากรอบหน้าจอ</span>

              </button>

              <button type="button" id="btn-settings-cam-flip" onclick="toggleRealCamFlip()" class="btn-file-select" style="padding:8px 10px; font-size:11px; white-space:nowrap;" title="กลับด้านภาพซ้าย-ขวา">

                ↔ กลับซ้าย-ขวา

              </button>

            </div>



            <div style="font-size:10px; color:#94a3b8; line-height:1.4;">

              🟢 <b>วิธีตั้งค่า:</b> กดเปิดกล้องด้านบน จากนั้นใช้นิ้วหรือเมาส์ <b>ลากกรอบสีเขียว</b> บนภาพกล้องให้คลุมเฉพาะหน้าจอวิทยุ IC-2300H (หรือเลื่อนสไลเดอร์ด้านล่าง) แล้วกดปุ่ม <b>บันทึกและล็อกตำแหน่งกรอบ</b>

            </div>



            <!-- จอภาพเต็มจากกล้อง + กรอบสีเขียวสำหรับลากกำหนดตำแหน่ง -->

            <div id="settings-cam-full-wrap" style="position:relative; width:100%; min-height:150px; background:#000; border:1.5px solid #334155; border-radius:8px; overflow:hidden; display:flex; align-items:center; justify-content:center;">

              <img id="settings-cam-raw-img" alt="Camera Calibration Feed" crossorigin="anonymous" style="width:100%; height:auto; max-height:240px; object-fit:contain; display:none;" />

              <canvas id="settings-cam-roi-canvas" style="position:absolute; top:0; left:0; width:100%; height:100%; cursor:crosshair; touch-action:none; z-index:5; display:none;"></canvas>

              <div id="settings-cam-placeholder" style="padding:20px 12px; text-align:center; color:#64748b; font-size:11px; line-height:1.5;">

                📷 กดปุ่ม <b>"เปิดกล้องเพื่อตั้งค่ากรอบหน้าจอ"</b> ด้านบน<br>เพื่อดึงภาพสดจากกล้องมาลากกรอบสีเขียว

              </div>

            </div>



            <!-- สไลเดอร์ปรับละเอียด ซ้าย-ขวา / บน-ล่าง / กว้าง-สูง -->

            <div style="display:grid; grid-template-columns:1fr 1fr; gap:6px; background:rgba(15,23,42,0.7); padding:8px; border-radius:8px; border:1px solid #1e293b;">

              <div>

                <div style="display:flex; justify-content:space-between; font-size:10px; color:#cbd5e1; margin-bottom:2px;">

                  <span>แนวนอน (X):</span><b id="lbl-set-roix" style="color:#38bdf8;">8%</b>

                </div>

                <input type="range" id="rng-set-roix" min="0" max="85" value="8" oninput="onSettingsRoiSliderChange()" style="width:100%; accent-color:#22c55e;">

              </div>

              <div>

                <div style="display:flex; justify-content:space-between; font-size:10px; color:#cbd5e1; margin-bottom:2px;">

                  <span>แนวตั้ง (Y):</span><b id="lbl-set-roiy" style="color:#38bdf8;">22%</b>

                </div>

                <input type="range" id="rng-set-roiy" min="0" max="85" value="22" oninput="onSettingsRoiSliderChange()" style="width:100%; accent-color:#22c55e;">

              </div>

              <div>

                <div style="display:flex; justify-content:space-between; font-size:10px; color:#cbd5e1; margin-bottom:2px;">

                  <span>ความกว้าง (W):</span><b id="lbl-set-roiw" style="color:#38bdf8;">84%</b>

                </div>

                <input type="range" id="rng-set-roiw" min="15" max="100" value="84" oninput="onSettingsRoiSliderChange()" style="width:100%; accent-color:#22c55e;">

              </div>

              <div>

                <div style="display:flex; justify-content:space-between; font-size:10px; color:#cbd5e1; margin-bottom:2px;">

                  <span>ความสูง (H):</span><b id="lbl-set-roih" style="color:#38bdf8;">48%</b>

                </div>

                <input type="range" id="rng-set-roih" min="15" max="100" value="48" oninput="onSettingsRoiSliderChange()" style="width:100%; accent-color:#22c55e;">

              </div>

            </div>



            <!-- ปุ่มบันทึกและล็อกตำแหน่งกรอบ (Lock Position) -->

            <button type="button" id="btn-settings-lock-roi" onclick="toggleSettingsRoiLock()" style="width:100%; padding:9px 12px; border-radius:8px; font-size:12px; font-weight:800; cursor:pointer; border:1px solid #22c55e; background:linear-gradient(135deg, #16a34a, #15803d); color:#ffffff; box-shadow:0 3px 10px rgba(22,163,74,0.35);">

              🔒 บันทึกและล็อกตำแหน่งกรอบ (Lock Position)

            </button>



            <!-- ตัวอย่างภาพเฉพาะในกรอบสีเขียวที่จะนำไปแสดงที่หน้าจอหลักด้านนอก -->

            <div style="background:#05080f; border:1.5px solid #22c55e; border-radius:8px; padding:6px;">

              <div style="font-size:9.5px; color:#86efac; font-family:monospace; margin-bottom:4px; display:flex; justify-content:space-between;">

                <span>👁️ ตัวอย่างหน้าจอจริงที่จะแสดงที่หน้าหลัก (Cropped Preview):</span>

                <span id="settings-cam-res-info" style="color:#38bdf8;">READY</span>

              </div>

              <canvas id="settings-cam-preview-canvas" width="800" height="230" style="width:100%; height:auto; aspect-ratio:800/230; display:block; background:#000; border-radius:5px;"></canvas>

            </div>

          </div>

        </div>

      </div>



      <!-- ================================================================

           📻 ตั้งค่าช่องความถี่ (Memory CH)

           ================================================================ -->

      <div class="settings-blue-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">📻 10. ตั้งค่าช่องความถี่ (Memory CH)</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">

          <div style="background:rgba(2,6,23,0.7); border:1px solid rgba(56,189,248,0.3); border-radius:10px; padding:10px; display:flex; flex-direction:column; gap:8px;">

            <div style="font-size:10.5px; color:#94a3b8; line-height:1.4;">

              💡 บันทึกช่องตรงกับ Memory บนเครื่องวิทยุสื่อสาร เพื่อให้การกด UP / DOWN บนแอปตรงกับช่องจริงบนวิทยุ สามารถเพิ่มหรือลบช่องได้อย่างอิสระ

            </div>

            <!-- ตำแหน่งช่องปัจจุบัน (Current Active Channel Position Sync) -->
            <div style="background:rgba(15,23,42,0.9); border:1px solid rgba(56,189,248,0.35); border-radius:8px; padding:10px 12px; display:flex; flex-direction:column; gap:8px;">
              <div style="display:flex; justify-content:space-between; align-items:center; flex-wrap:wrap; gap:6px;">
                <span style="font-size:11.5px; font-weight:800; color:#38bdf8; display:flex; align-items:center; gap:5px;">
                  🎯 ตำแหน่งช่องปัจจุบัน :
                </span>
                <span id="ch-ocr-status-badge" style="font-size:10px; padding:2px 8px; border-radius:4px; background:#065f46; color:#34d399; font-family:monospace; font-weight:700;">
                  พร้อมใช้งาน
                </span>
              </div>

              <div style="display:flex; gap:8px; align-items:center; width:100%; box-sizing:border-box;">
                <!-- เมนูดรอปดาวน์เลือกตำแหน่งช่องปัจจุบัน (มีข้อมูลครบถ้วนทั้งเลขช่อง, ความถี่, กำลังส่ง) -->
                <select id="select-quick-active-ch"
                  style="flex:1; min-width:0; height:34px; background:#0f172a; border:1px solid rgba(56,189,248,0.4); border-radius:6px; color:#f8fafc; font-size:12px; font-weight:700; padding:0 8px; outline:none; cursor:pointer; box-sizing:border-box;">
                  <option value="">-- เลือกช่องปัจจุบัน --</option>
                </select>

                <!-- ปุ่มบันทึก -->
                <button type="button" id="btn-save-current-ch" onclick="saveCurrentChannelPosition()"
                  style="flex-shrink:0; height:34px; white-space:nowrap; background:linear-gradient(135deg, #0284c7, #2563eb); color:#fff; border:none; border-radius:6px; padding:0 14px; font-size:12px; font-weight:800; cursor:pointer; display:flex; align-items:center; justify-content:center; gap:5px; box-shadow:0 2px 6px rgba(37,99,235,0.4); box-sizing:border-box;">
                  <span>💾</span><span>บันทึก</span>
                </button>
              </div>

              <div id="ch-ocr-feedback" style="font-size:10px; color:#94a3b8; line-height:1.4;">
                * บันทึกเลขช่องที่หน้าจอวิทยุกำลังแสดงผลอยู่ เพื่อให้ระบบรู้ตำแหน่งปัจจุบัน เมื่อกดปุ่ม UP / DOWN บนแอปจะเลื่อนช่องได้ตรงกัน 100%
              </div>
            </div>





            <!-- แถบหัวตาราง & ปุ่มนำเข้า/ส่งออก/เพิ่มช่อง -->

            <div style="display:flex; justify-content:space-between; align-items:center; padding-bottom:4px; border-bottom:1px solid rgba(56,189,248,0.2); flex-wrap:wrap; gap:4px;">

              <span style="font-size:11px; font-weight:800; color:#38bdf8;">📋 รายการช่อง Memory:</span>

              <div style="display:flex; gap:4px; align-items:center;">
                <input type="file" id="input-import-memory-file" accept=".txt,.csv" style="display:none;" onchange="handleMemoryFileImport(event)" />
                <button type="button" onclick="document.getElementById('input-import-memory-file').click()" class="profile-btn-add" style="display:flex; align-items:center; gap:3px; padding:3px 7px; font-size:10.5px; border-radius:6px; cursor:pointer; background:#0284c7; color:#fff;" title="นำเข้าไฟล์ช่องความจำ (M.txt)">
                  📁 นำเข้าไฟล์
                </button>
                <button type="button" onclick="exportMemoryChannelsToFile()" class="profile-btn-add" style="display:flex; align-items:center; gap:3px; padding:3px 7px; font-size:10.5px; border-radius:6px; cursor:pointer; background:#334155; color:#cbd5e1;" title="ส่งออกรายการช่องเป็นไฟล์ข้อความ">
                  📥 ส่งออก
                </button>
                <button type="button" onclick="addMemoryChannelRow()" class="profile-btn-add" style="display:flex; align-items:center; gap:3px; padding:3px 8px; font-size:10.5px; border-radius:6px; cursor:pointer;" title="เพิ่มช่องความถี่ (+)">
                  ➕ เพิ่มช่อง
                </button>
              </div>

            </div>



            <!-- ตารางหัวคอลัมน์ -->

            <div style="display:flex; gap:6px; align-items:center; font-size:10px; font-weight:700; color:#cbd5e1; padding:0 2px;">

              <span style="width:22px; text-align:center;">ย้าย</span>

              <span style="width:38px; text-align:center;">ช่อง</span>

              <span style="flex:1; text-align:center;">ความถี่หน้าเครื่อง (MHz)</span>

              <span style="width:56px; text-align:center;">กำลังส่ง</span>

              <span style="width:26px; text-align:center;">ลบ</span>

            </div>



            <!-- รายการช่องทั้งหมด (สร้างแบบ Dynamic) -->

            <div id="memory-channels-container" style="display:flex; flex-direction:column; gap:6px; max-height:220px; overflow-y:auto; padding-right:2px;">

              <!-- แถวจะถูกเรนเดอร์โดย JavaScript -->

            </div>

          </div>

        </div>

      </div>



      <!-- ================================================================

           🌐 ตั้งค่า DDNS (No-IP)

           ================================================================ -->

      <div class="settings-blue-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">🌐 11. ตั้งค่า DDNS (No-IP / DuckDNS)</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">

          <div style="background:rgba(2,6,23,0.7); border:1px solid rgba(56,189,248,0.3); border-radius:10px; padding:12px; display:flex; flex-direction:column; gap:8px;">

            <div style="font-size:10.5px; color:#94a3b8;">กล่องจะอัปเดต IP ไปยังผู้ให้บริการ DDNS ที่เลือกให้อัตโนมัติ</div>

            <select id="ddns-provider" onchange="onDdnsProviderChange()" style="width:100%; padding:9px; background:#020617; border:1px solid #334155; border-radius:7px; color:#f1f5f9; font-size:13px;">

              <option value="noip">No-IP (ddns.net)</option>

              <option value="duckdns">DuckDNS (duckdns.org - ฟรีถาวร)</option>

            </select>

            <input id="ddns-host" type="text" placeholder="Hostname เช่น xxx.ddns.net" autocomplete="off" style="width:100%; padding:9px; background:#020617; border:1px solid #334155; border-radius:7px; color:#f1f5f9; font-size:13px;">

            <input id="ddns-user" type="text" placeholder="Username / DDNS Key" autocomplete="off" style="width:100%; padding:9px; background:#020617; border:1px solid #334155; border-radius:7px; color:#f1f5f9; font-size:13px;">

            <input id="ddns-pass" type="text" placeholder="Password" autocomplete="off" style="width:100%; padding:9px; background:#020617; border:1px solid #334155; border-radius:7px; color:#f1f5f9; font-size:13px;">

            <label style="font-size:12px; color:#cbd5e1; display:flex; align-items:center; gap:6px;"><input type="checkbox" id="ddns-enabled"> เปิดใช้งาน</label>

            <button type="button" onclick="saveDdnsToStation()" style="padding:10px; border-radius:8px; border:1px solid #38bdf8; background:linear-gradient(135deg,#0284c7,#0369a1); color:#fff; font-weight:800; cursor:pointer;">💾 บันทึก</button>

            <div style="font-size:12px; color:#e2e8f0; font-family:monospace; line-height:1.6;">

              <div>สถานะ: <span id="ddns-status">-</span></div>

              <div>IP ล่าสุด: <span id="ddns-last-ip">-</span></div>

            </div>

          </div>

        </div>

      </div>



      <!-- ================================================================
           📼 บันทึกเสียงภาครับ (Android Voice Log)
           ================================================================ -->
      <div class="settings-blue-group settings-local-group" id="android-rx-rec-group">
        <div class="settings-group-header" onclick="toggleSettingsGroup(this); if(this.parentElement.classList.contains('open')) androidRxRecRefreshUI();">
          <label class="settings-group-title">📼 12. บันทึกเสียงภาครับ (Voice Log)</label>
          <span class="settings-group-arrow">▶</span>
        </div>
        <div class="settings-group-body">
          <div style="background:rgba(2,6,23,0.7); border:1px solid rgba(56,189,248,0.28); border-radius:10px; padding:10px; display:flex; flex-direction:column; gap:8px;">

            <label style="display:flex; align-items:center; justify-content:space-between; gap:8px; background:rgba(15,23,42,0.85); border:1px solid #1e293b; border-radius:8px; padding:8px 10px; cursor:pointer;">
              <div>
                <div style="font-size:11.5px; font-weight:700; color:#e2e8f0;">🎙️ เปิดบันทึกเสียงรับอัตโนมัติ</div>
                <div style="font-size:10px; color:#64748b;">บันทึกทุกครั้งที่มีสัญญาณเสียงรับเข้ามา</div>
              </div>
              <input type="checkbox" id="chk-android-rx-rec" onchange="onAndroidRxRecToggleChange()" style="width:17px; height:17px; accent-color:#10b981; cursor:pointer; flex-shrink:0;">
            </label>

            <label style="display:flex; align-items:center; justify-content:space-between; gap:8px; background:rgba(15,23,42,0.85); border:1px solid #1e293b; border-radius:8px; padding:8px 10px; cursor:pointer;">
              <div>
                <div style="font-size:11.5px; font-weight:700; color:#e2e8f0;">⬇️ บันทึกลง Downloads อัตโนมัติ</div>
                <div style="font-size:10px; color:#64748b;">ส่งออก .wav ไปยัง Downloads/KCLINK_RSC1 ทันที</div>
              </div>
              <input type="checkbox" id="chk-android-rx-auto-dl" onchange="onAndroidRxRecToggleChange()" style="width:17px; height:17px; accent-color:#38bdf8; cursor:pointer; flex-shrink:0;">
            </label>

            <div style="display:flex; align-items:center; justify-content:space-between; gap:6px; padding-top:2px;">
              <span id="android-rx-rec-summary" style="font-size:10.5px; font-weight:700; color:#7dd3fc;">บันทึกไว้: 0 / 20 คลิป</span>
              <div style="display:flex; gap:6px;">
                <button type="button" onclick="androidRxRecRefreshUI()" style="font-size:10.5px; font-weight:700; color:#cbd5e1; background:#1e293b; border:1px solid #334155; border-radius:6px; padding:4px 8px; cursor:pointer;">🔄 รีเฟรช</button>
                <button type="button" onclick="androidRxRecClearAll()" style="font-size:10.5px; font-weight:700; color:#fca5a5; background:rgba(127,29,29,0.4); border:1px solid rgba(239,68,68,0.4); border-radius:6px; padding:4px 8px; cursor:pointer;">🗑️ ล้างทั้งหมด</button>
              </div>
            </div>

            <div id="android-rx-rec-list" style="max-height:240px; overflow-y:auto; display:flex; flex-direction:column; gap:6px; padding-right:2px;">
              <div style="text-align:center; padding:14px; font-size:11px; color:#64748b;">ยังไม่มีประวัติเสียงบันทึก</div>
            </div>
          </div>
        </div>
      </div>

      <!-- ================================================================

           ⚡ ตั้งค่าการ Update Version

           ================================================================ -->

      <div class="settings-blue-group settings-local-group">

        <div class="settings-group-header" onclick="toggleSettingsGroup(this)">

          <label class="settings-group-title">⚡ 13. ตั้งค่าการ Update Version</label>

          <span class="settings-group-arrow">▶</span>

        </div>

        <div class="settings-group-body">

          <!-- กล่องอัปเดตแอปพลิเคชัน Android (.APK) -->

          <div style="background:rgba(2,6,23,0.7); border:1px solid rgba(56,189,248,0.3); border-radius:10px; padding:12px; display:flex; flex-direction:column; gap:8px;">

            <!-- Header & Current Version -->

            <div style="display:flex; justify-content:space-between; align-items:center;">

              <div style="font-size:11.5px; font-weight:800; color:#38bdf8; display:flex; align-items:center; gap:6px;">

                <span>📱</span> แอป Android (KCLINK RSC-1)

              </div>

              <div style="font-size:10px; font-weight:700; background:rgba(3,105,161,0.5); color:#7dd3fc; padding:2px 8px; border-radius:12px; border:1px solid #0284c7;">

                NOW : <span id="currentAppVersionText">V1.0</span>

              </div>

            </div>



            <!-- Dynamic Update Status Box -->

            <div id="apkUpdateResultBox" style="background:rgba(15,23,42,0.8); border:1px dashed #334155; border-radius:8px; padding:10px; font-size:11px; line-height:1.45; color:#cbd5e1;">

              <div id="apkUpdateStatusMsg" style="color:#94a3b8;">

                กดปุ่มด้านล่างเพื่อตรวจสอบไฟล์ APK เวอร์ชันใหม่

              </div>

              <!-- Progress Bar (Hidden by default) -->

              <div id="apkDownloadProgressContainer" style="display:none; margin-top:8px;">

                <div style="display:flex; justify-content:space-between; font-size:10px; font-weight:700; color:#38bdf8; margin-bottom:4px;">

                  <span id="apkDownloadStatusText">กำลังดาวน์โหลด APK...</span>

                  <span id="apkDownloadPercentText">0%</span>

                </div>

                <div style="width:100%; height:6px; background:#1e293b; border-radius:4px; overflow:hidden;">

                  <div id="apkDownloadProgressBar" style="width:0%; height:100%; background:linear-gradient(90deg, #0284c7, #38bdf8); transition:width 0.15s ease;"></div>

                </div>

              </div>

            </div>



            <!-- Action Buttons Group -->

            <div style="display:flex; flex-direction:column; gap:6px;">

              <!-- Primary Action Button: Check -->

              <button type="button" id="btnCheckApkUpdate" onclick="checkGitHubApkUpdate()" class="btn-file-select" style="width:100%; display:flex; justify-content:center; align-items:center; gap:6px; padding:9px 12px; font-weight:700; color:#38bdf8; border-color:#0284c7; background:rgba(2,132,199,0.18); font-size:11.5px; border-radius:6px; cursor:pointer;">

                🔍 ตรวจสอบเวอร์ชันล่าสุด (Check Update)

              </button>



              <!-- Download Button (Dynamic, shows when new version found) -->

              <button type="button" id="btnDownloadApkUpdate" onclick="startApkDownloadAndUpdate()" style="display:none; width:100%; justify-content:center; align-items:center; gap:6px; padding:9px 12px; font-weight:800; color:#ffffff; border:1px solid #10b981; background:linear-gradient(135deg, #059669, #10b981); font-size:12px; border-radius:6px; cursor:pointer; box-shadow:0 0 12px rgba(16,185,129,0.4);">

                📥 ดาวน์โหลดและอัปเดต APK ทันที

              </button>

            </div>

          </div>

          <!-- กล่องคืนค่าโรงงาน (Factory Reset ESP32-S3) -->
          <div style="margin-top:10px; background:rgba(69,10,10,0.35); border:1px solid rgba(239,68,68,0.38); border-radius:10px; padding:12px; display:flex; flex-direction:column; gap:8px;">
            <div style="font-size:11.5px; font-weight:800; color:#fca5a5; display:flex; align-items:center; gap:6px;">
              <span>🏭</span> คืนค่าโรงงาน (Factory Reset)
            </div>
            <button type="button" id="btnFactoryReset" onclick="confirmFactoryReset()" style="width:100%; display:flex; justify-content:center; align-items:center; gap:6px; padding:9px 12px; font-weight:800; color:#ffffff; border:1px solid #ef4444; background:linear-gradient(135deg, #b91c1c, #dc2626); font-size:11.5px; border-radius:6px; cursor:pointer;">
              🔄 คืนค่าโรงงาน (Factory Reset)
            </button>
          </div>


        </div>

      </div>

      </div> <!-- /settings-accordion-stack -->



      <!-- ปุ่มบันทึกการตั้งค่า -->

      <button id="btn-settings-save" onclick="saveSettings()" class="btn-save" style="margin-top:10px; font-size:13px; padding:10px; font-weight:800; background:linear-gradient(135deg, #0284c7, #0369a1); box-shadow:0 4px 14px rgba(2,132,199,0.35);">

        💾 บันทึกการตั้งค่า

      </button>

    </div>

  </div>



  <!-- OFFICIAL LOGOUT PROGRESS POPUP MODAL -->

  <div id="logout-progress-modal" class="modal-backdrop">

    <div class="modal-content logout-modal-card">

      <div class="logout-spinner-wrap">

        <div class="logout-spinner-ring"></div>

        <div class="logout-icon-center">📡</div>

      </div>

      <div class="logout-modal-title">กำลังออกจากระบบ</div>

      <div class="logout-modal-sub">

        กำลังตัดการเชื่อมต่อสถานี <span id="logout-modal-user" class="logout-user-tag"></span>

      </div>

      <div class="logout-bar-track">

        <div class="logout-bar-progress"></div>

      </div>

      <div class="logout-status-hint">บันทึกประวัติและคืนสถานะสแตนด์บายเรียบร้อยแล้ว</div>

    </div>

  </div>



  <!-- OFFICIAL EXIT APP PROGRESS POPUP MODAL -->

  <div id="exit-progress-modal" class="modal-backdrop">

    <div class="modal-content logout-modal-card" style="border-color: rgba(239, 68, 68, 0.45); box-shadow: 0 10px 30px rgba(220, 38, 38, 0.35);">

      <div class="logout-spinner-wrap">

        <div class="logout-spinner-ring" style="border-top-color: #ef4444; border-right-color: #dc2626;"></div>

        <div class="logout-icon-center" style="display:flex;align-items:center;justify-content:center;"><svg width="28" height="28" viewBox="0 0 24 24" fill="none" stroke="#ef4444" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round"><path d="M18.36 6.64a9 9 0 1 1-12.73 0"></path><line x1="12" y1="2" x2="12" y2="12"></line></svg></div>

      </div>

      <div class="logout-modal-title" style="color: #ef4444;">กำลังปิดโปรแกรม...</div>

      <div class="logout-modal-sub">

        ออกจากระบบ Android สมบูรณ์ (ไม่ทำงานเบื้องหลัง)

      </div>

      <div class="logout-bar-track" style="border-color: rgba(239, 68, 68, 0.3);">

        <div class="logout-bar-progress" style="background: linear-gradient(90deg, #ef4444, #f87171); animation-duration: 0.5s;"></div>

      </div>

      <div class="logout-status-hint">บันทึกสถานะและตัดการเชื่อมต่อวิทยุเรียบร้อย</div>

    </div>

  </div>



</div>



  <!-- CONNECTION / LOGIN ERROR POPUP MODAL -->

  <div id="conn-error-modal" class="modal-backdrop">

    <div class="modal-content" style="max-width: 380px; text-align: center; border-color: rgba(239, 68, 68, 0.4);">

      <div style="font-size: 38px; margin-bottom: 6px;">⚠️</div>

      <div class="modal-title" style="color: #ef4444; font-size: 16px; margin-bottom: 10px; font-weight:800;">

        ไม่สามารถเชื่อมต่อได้

      </div>

      <div id="conn-error-modal-msg" style="font-size: 13px; color: #cbd5e1; line-height: 1.5; margin-bottom: 18px; word-break: break-word;">

        กรุณาใส่ username/password และลิ้งในการเชื่อมต่อให้ถูกต้อง

      </div>

      <div style="display: flex; gap: 8px;">

        <button type="button" onclick="closeConnErrorModal(); openSettingsModal();" class="btn-save" style="flex: 1; background: linear-gradient(135deg, #0284c7, #0369a1); font-size: 12px; padding: 9px 12px;">

          ⚙️ ไปที่การตั้งค่า (Settings)

        </button>

        <button type="button" onclick="closeConnErrorModal()" class="btn-reset-key" style="padding: 9px 14px; font-size: 12px;">

          ปิด

        </button>

      </div>

    </div>

  </div>



  <!-- Hidden legacy elements for backward JS compatibility -->

  <div id="login-modal" style="display:none;">

    <div id="login-error-msg"></div>

    <div id="login-target-display"></div>

    <div id="login-target-hint"></div>

    <input id="input-callsign">

    <input id="input-passcode">

    <button id="btn-login-submit"></button>

  </div>



  <!-- ====================================================================

       UNIFIED JAVASCRIPT: AUTH, AUDIO, SPECTRUM & WEBSOCKET

       ==================================================================== -->

  <script>

    // ------------------------------------------------------------------------

    // MULTI-LINK PROFILES & LOCAL CLIENT STORAGE ENGINE (SERVER / USER / TONES)

    // ------------------------------------------------------------------------

    let connectionProfiles = [];

    let activeProfileId = "";

    let connectionMode = localStorage.getItem("kclink_conn_mode") || "MANUAL";

    var isPttPressed = false;

    var isTxActive = false;

    var isRxActive = false;

    var isPttToggleMode = localStorage.getItem("kclink_ptt_toggle_mode") === "true";

    var isPttLocked = localStorage.getItem("kclink_ptt_locked") === "true";

    var isCapturingKey = false;

    var audioCtx = null;

    var rxGainNode = null;

    var rxDeGritFilter = null;

    var audioMicGain = parseFloat(localStorage.getItem("kclink_mic_gain")) || 1.0;

    var audioSpeakerGain = parseFloat(localStorage.getItem("kclink_speaker_gain")) || 1.5;

    var audioAgcEnabled = localStorage.getItem("kclink_audio_agc") !== "false";
    var txNoiseFilterEnabled = localStorage.getItem("kclink_tx_noise_filter") !== "false";

    var btnPtt = null;

    var currentSpeakerText = null;

    var pttSubText = null;

    var classicTagTx = null;

    var classicTagBusy = null;

    var scopeBadgeTx = null;

    var scopeBadgeBusy = null;



    function getSavedProfiles() {

      try {

        const raw = localStorage.getItem("kclink_profiles");

        if (raw) {

          const parsed = JSON.parse(raw);

          if (Array.isArray(parsed) && parsed.length > 0) {

            let changed = false;

            parsed.forEach(p => {

              if (p.id === "srv_1" && (p.name === "เซิร์ฟเวอร์หลัก (Default)" || p.name === "KCLINK1" || p.host === "kclink.ddns.net" || p.host === "192.168.1.111" || !p.host)) {

                p.name = "Local";

                p.host = "192.168.1.245";

                p.port = "80";

                changed = true;

              }

              p.port = (p.port || "").trim() || "80";

            });

            if (changed) {

              localStorage.setItem("kclink_profiles", JSON.stringify(parsed));

              const act = parsed.find(p => p.id === localStorage.getItem("kclink_active_profile_id")) || parsed[0];

              localStorage.setItem("kclink_ddns_host", act.host || "192.168.1.245");

              localStorage.setItem("kclink_ddns_port", act.port || "80");

            }

            return parsed;

          }

        }

      } catch(e) {}

      const initial = [

        {

          id: "srv_1",

          name: "Local",

          host: "192.168.1.245",

          port: "80"

        }

      ];

      localStorage.setItem("kclink_profiles", JSON.stringify(initial));

      localStorage.setItem("kclink_active_profile_id", "srv_1");

      localStorage.setItem("kclink_ddns_host", "192.168.1.245");

      localStorage.setItem("kclink_ddns_port", "80");

      return initial;

    }



    function loadProfilesFromStorage() {

      connectionProfiles = getSavedProfiles();

      activeProfileId = localStorage.getItem("kclink_active_profile_id") || connectionProfiles[0].id;

      if (!connectionProfiles.some(p => p.id === activeProfileId)) {

        activeProfileId = connectionProfiles[0].id;

      }

    }



    function getActiveProfile() {

      if (!connectionProfiles || connectionProfiles.length === 0) {

        loadProfilesFromStorage();

      }

      return connectionProfiles.find(p => p.id === activeProfileId) || connectionProfiles[0];

    }



    function populateProfileSelectUI() {

      const sel = document.getElementById("sel-connection-profile");

      const countBadge = document.getElementById("profile-count-badge");

      if (!sel) return;

      sel.innerHTML = "";

      connectionProfiles.forEach((prof, idx) => {

        const num = idx + 1;

        const opt = document.createElement("option");

        opt.value = prof.id;

        const namePart = prof.name ? prof.name : ("Server " + num);

        const addrPart = prof.host ? ("(" + prof.host + ":" + (prof.port || "80") + ")") : "(ยังไม่ระบุ)";

        opt.innerText = num + ". " + namePart + " " + addrPart;

        if (prof.id === activeProfileId) opt.selected = true;

        sel.appendChild(opt);

      });

      if (countBadge) {

        countBadge.innerText = connectionProfiles.length + " เซิร์ฟเวอร์";

      }

      loadActiveProfileToInputs();

    }



    function getActiveSecurityCode() {
      const secInput = document.getElementById("input-server-sec-code");
      const settingsOpen = document.getElementById("settings-modal") && document.getElementById("settings-modal").classList.contains("open");
      if (settingsOpen && secInput) {
        return (secInput.value || "").replace(/\s+/g, "");
      }
      const prof = (typeof getActiveProfile === "function") ? getActiveProfile() : null;
      const code = (prof && typeof prof.securityCode === "string") ? prof.securityCode : (localStorage.getItem("kclink_server_sec_code") || "");
      return code.replace(/\s+/g, "");
    }

    function syncSecurityCodeToNative() {
      const code = getActiveSecurityCode();
      if (window.NativeBridge && typeof window.NativeBridge.setServerSecurityCode === "function") {
        try { window.NativeBridge.setServerSecurityCode(code); } catch (e) {}
      }
    }

    function loadActiveProfileToInputs() {

      const prof = getActiveProfile();

      if (!prof) return;



      const nameInput = document.getElementById("input-profile-name");

      const hostInput = document.getElementById("input-ddns-host");

      const portInput = document.getElementById("input-ddns-port");
      const secInput = document.getElementById("input-server-sec-code");



      if (nameInput) nameInput.value = prof.name || "";

      if (hostInput) hostInput.value = prof.host || "";

      if (portInput) portInput.value = prof.port || "80";
      if (secInput) secInput.value = (prof.securityCode || "").replace(/\s+/g, "");
      syncSecurityCodeToNative();



      const delBtn = document.getElementById("btn-del-profile");

      if (delBtn) {

        delBtn.disabled = connectionProfiles.length <= 1;

        delBtn.style.opacity = connectionProfiles.length <= 1 ? "0.4" : "1";

        delBtn.style.cursor = connectionProfiles.length <= 1 ? "not-allowed" : "pointer";

      }

    }



    function onSelectProfile(profId) {

      saveCurrentInputsToActiveProfile();

      activeProfileId = profId;

      localStorage.setItem("kclink_active_profile_id", activeProfileId);

      const curr = getActiveProfile();

      if (curr) {

        localStorage.setItem("kclink_ddns_host", curr.host || "");

        localStorage.setItem("kclink_ddns_port", curr.port || "80");
        localStorage.setItem("kclink_server_sec_code", (curr.securityCode || "").replace(/\s+/g, ""));
        syncSecurityCodeToNative();

      }

      loadActiveProfileToInputs();

      updateActiveLinkBadgeUI();

      const idx = connectionProfiles.indexOf(curr) + 1;

      showToast("สลับไปใช้ Server ลำดับที่ " + idx + ": " + (curr.name || curr.host), 2000);

    }



    function saveCurrentInputsToActiveProfile() {

      const prof = getActiveProfile();

      if (!prof) return;

      const nameInput = document.getElementById("input-profile-name");

      const hostInput = document.getElementById("input-ddns-host");

      const portInput = document.getElementById("input-ddns-port");
      const secInput = document.getElementById("input-server-sec-code");



      const idx = connectionProfiles.indexOf(prof) + 1;

      if (nameInput) prof.name = nameInput.value.trim() || ("Server " + idx);

      if (hostInput) prof.host = hostInput.value.trim();

      if (portInput) prof.port = portInput.value.trim() || "80";
      if (secInput) prof.securityCode = secInput.value.replace(/\s+/g, "");

      localStorage.setItem("kclink_profiles", JSON.stringify(connectionProfiles));

      localStorage.setItem("kclink_ddns_host", prof.host || "");

      localStorage.setItem("kclink_ddns_port", prof.port || "80");
      localStorage.setItem("kclink_server_sec_code", (prof.securityCode || "").replace(/\s+/g, ""));
      syncSecurityCodeToNative();

    }



    function onProfileFieldChange() {

      saveCurrentInputsToActiveProfile();

      const sel = document.getElementById("sel-connection-profile");

      if (sel && sel.selectedOptions && sel.selectedOptions[0]) {

        const prof = getActiveProfile();

        const idx = connectionProfiles.indexOf(prof) + 1;

        const namePart = prof.name ? prof.name : ("Server " + idx);

        const addrPart = prof.host ? ("(" + prof.host + ":" + (prof.port || "80") + ")") : "(ยังไม่ระบุ)";

        sel.selectedOptions[0].innerText = numPrefix(idx) + namePart + " " + addrPart;

      }

      updateActiveLinkBadgeUI();

    }



    function numPrefix(n) { return n + ". "; }



    function onUserFieldChange() {

      const userInput = document.getElementById("input-settings-callsign");

      if (userInput) {

        myCallsign = userInput.value.trim().toUpperCase() || "ANDROID";

        localStorage.setItem("kclink_callsign", myCallsign);

        sessionStorage.setItem("kclink_callsign", myCallsign);

      }

    }



    function onConnectionModeChange(mode) {

      connectionMode = mode;

      localStorage.setItem("kclink_conn_mode", connectionMode);

      const badge = document.getElementById("conn-mode-badge");

      const hint = document.getElementById("conn-mode-hint");

      if (badge) {

        badge.innerText = mode;

        badge.style.background = mode === "AUTO" ? "rgba(16,185,129,0.2)" : "#334155";

        badge.style.color = mode === "AUTO" ? "#34d399" : "#94a3b8";

      }

      // Check Accessibility Service status if native Android

      const screenOffBox = document.getElementById("screen-off-ptt-box");

      if (screenOffBox) {

        if (window.NativeBridge && window.NativeBridge.isAccessibilityServiceEnabled) {

          screenOffBox.style.display = "block";

          const isEnabled = window.NativeBridge.isAccessibilityServiceEnabled();

          const badge = document.getElementById("accessibility-status-badge");

          const btn = document.getElementById("btn-open-accessibility");

          if (badge) {

            if (isEnabled) {

              badge.style.background = "rgba(34,197,94,0.2)";

              badge.style.color = "#4ade80";

              badge.innerText = "✅ พร้อมทำงาน";

            } else {

              badge.style.background = "rgba(245,158,11,0.2)";

              badge.style.color = "#fbbf24";

              badge.innerText = "⚠️ ยังไม่เปิดสิทธิ์";

            }

          }

          if (btn) {

            btn.style.display = isEnabled ? "none" : "inline-block";

          }

        } else {

          screenOffBox.style.display = "none";

        }

      }



      if (hint) {

        hint.innerHTML = mode === "AUTO"

          ? "🚀 <b>AUTO</b>: เมื่อเปิดโปรแกรม android ขึ้นมา จะทำการเชื่อมต่อและ login อัตโนมัติทันที"

          : "";

      }

    }



    function createNewProfile() {

      saveCurrentInputsToActiveProfile();

      const newNum = connectionProfiles.length + 1;

      const newId = "srv_" + Date.now();

      const newProf = {

        id: newId,

        name: "Server " + newNum,

        host: "",

        port: "80"

      };

      connectionProfiles.push(newProf);

      activeProfileId = newId;

      localStorage.setItem("kclink_active_profile_id", activeProfileId);

      localStorage.setItem("kclink_profiles", JSON.stringify(connectionProfiles));

      localStorage.setItem("kclink_ddns_host", newProf.host || "");

      localStorage.setItem("kclink_ddns_port", newProf.port || "80");



      populateProfileSelectUI();

      const hostInput = document.getElementById("input-ddns-host");

      if (hostInput) {

        hostInput.focus();

      }

      updateActiveLinkBadgeUI();

      showToast("➕ เพิ่ม Server ลำดับที่ " + newNum + " เรียบร้อยแล้ว กรุณาระบุ Host/Port", 3000);

    }



    function deleteCurrentProfile() {

      if (connectionProfiles.length <= 1) {

        showToast("⚠️ ไม่สามารถลบได้: ต้องมีข้อมูล Server อย่างน้อย 1 รายการ", 3000);

        return;

      }

      const curr = getActiveProfile();

      const idx = connectionProfiles.indexOf(curr) + 1;

      if (confirm("คุณต้องการลบข้อมูล Server ลำดับที่ " + idx + " \"" + (curr.name || 'Server ' + idx) + "\" หรือไม่?")) {

        connectionProfiles = connectionProfiles.filter(p => p.id !== curr.id);

        activeProfileId = connectionProfiles[0].id;

        localStorage.setItem("kclink_active_profile_id", activeProfileId);

        localStorage.setItem("kclink_profiles", JSON.stringify(connectionProfiles));

        const remActive = getActiveProfile();

        if (remActive) {

          localStorage.setItem("kclink_ddns_host", remActive.host || "");

          localStorage.setItem("kclink_ddns_port", remActive.port || "80");

        }

        populateProfileSelectUI();

        updateActiveLinkBadgeUI();

        showToast("✓ ลบข้อมูล Server เรียบร้อยแล้ว", 2500);

      }

    }



    function updateActiveLinkBadgeUI() {
      cachedCamBaseUrl = "";

      const prof = getActiveProfile();

      if (!prof) return;

      const idx = connectionProfiles.indexOf(prof) + 1;

      const label = prof.name || prof.host || ("Server " + idx);

      const text = "📡 " + idx + ". " + label;

      const title = "Server ที่เลือก: " + idx + ". " + label + " (" + (prof.host || "ยังไม่ระบุ") + ":" + (prof.port || "80") + ") - แตะเพื่อตั้งค่า";



      const targets = [

        document.getElementById("header-active-link-badge"),

        document.getElementById("scope-header-active-link-badge"),

        document.getElementById("user-active-link-badge")

      ];

      const applyBadge = (b) => {

        if (!b) return;

        b.innerText = text;

        b.title = title;

        if (isLoggedIn) {

          b.classList.add("online");

          b.classList.remove("offline");

        } else {

          b.classList.remove("online");

          b.classList.add("offline");

        }

      };



      targets.forEach(applyBadge);

      document.querySelectorAll(".header-link-pill").forEach(applyBadge);

    }



    function openExternalUrl(url) {

      if (window.NativeBridge && typeof window.NativeBridge.openBrowser === "function") {

        try {

          window.NativeBridge.openBrowser(url);

          return;

        } catch(e) {}

      }

      window.open(url, "_blank");

    }



    // ------------------------------------------------------------------------

    // GITHUB APK UPDATE SYSTEM

    // ------------------------------------------------------------------------

    let latestApkReleaseInfo = null;

    const FALLBACK_APP_VERSION = "1.0";



    function getInstalledAppVersion() {

      if (window.NativeBridge && typeof window.NativeBridge.getAppVersion === "function") {

        try {

          const v = window.NativeBridge.getAppVersion();

          if (v) return String(v).trim();

        } catch(e) {}

      }

      return FALLBACK_APP_VERSION;

    }



    function initAppVersionUI() {

      const v = getInstalledAppVersion();

      const el = document.getElementById("currentAppVersionText");

      if (el) {

        el.textContent = "V" + (v || "").replace(/^[vV]/, "");

      }

    }



    function compareSemVer(v1, v2) {

      const p1 = (v1 || "").replace(/^[vV]/, "").split(".").map(n => parseInt(n, 10) || 0);

      const p2 = (v2 || "").replace(/^[vV]/, "").split(".").map(n => parseInt(n, 10) || 0);

      const maxLen = Math.max(p1.length, p2.length);

      for (let i = 0; i < maxLen; i++) {

        const num1 = p1[i] || 0;

        const num2 = p2[i] || 0;

        if (num1 > num2) return 1;

        if (num1 < num2) return -1;

      }

      return 0;

    }



    function escapeHtmlSafe(str) {

      if (!str) return "";

      return String(str)

        .replace(/&/g, "&amp;")

        .replace(/</g, "&lt;")

        .replace(/>/g, "&gt;")

        .replace(/"/g, "&quot;")

        .replace(/'/g, "&#039;");

    }



    async function checkGitHubApkUpdate() {

      const statusMsg = document.getElementById("apkUpdateStatusMsg");

      const btnCheck = document.getElementById("btnCheckApkUpdate");

      const btnDownload = document.getElementById("btnDownloadApkUpdate");

      const progContainer = document.getElementById("apkDownloadProgressContainer");



      if (progContainer) progContainer.style.display = "none";

      if (btnDownload) btnDownload.style.display = "none";



      const repo = "xcute14/RSC-1";

      const apiUrl = "https://api.github.com/repos/" + repo + "/releases/latest";



      if (statusMsg) {

        statusMsg.innerHTML = '<span style="color:#38bdf8;">⏳ กำลังตรวจสอบเวอร์ชันล่าสุด...</span>';

      }

      if (btnCheck) {

        btnCheck.disabled = true;

        btnCheck.innerHTML = '⏳ กำลังตรวจสอบ...';

      }



      try {

        const resp = await fetch(apiUrl, {

          headers: { "Accept": "application/vnd.github.v3+json" }

        });



        if (!resp.ok) {

          if (resp.status === 404) {

            const curVer = getInstalledAppVersion();

            const displayVer = "V" + (curVer || "").replace(/^[vV]/, "");

            if (statusMsg) {

              statusMsg.innerHTML = '<div style="color:#10b981; font-weight:700; display:flex; align-items:center; gap:6px;"><span>✅</span> คุณกำลังใช้งานเวอร์ชันล่าสุด (' + escapeHtmlSafe(displayVer) + ')</div>';

            }

            return;

          }

          throw new Error("HTTP " + resp.status + " - " + resp.statusText);

        }



        const data = await resp.json();

        latestApkReleaseInfo = data;

        const latestTag = data.tag_name || "";

        const curVer = getInstalledAppVersion();



        const isNewer = compareSemVer(latestTag, curVer) > 0;



        let apkAsset = null;

        if (Array.isArray(data.assets)) {

          apkAsset = data.assets.find(a => (a.name || "").toLowerCase().endsWith(".apk"));

        }



        if (isNewer) {

          const releaseName = data.name || latestTag;

          const releaseNotes = (data.body || "").trim();

          let notesHtml = "";

          if (releaseNotes) {

            notesHtml = '<div style="font-size:10px; color:#94a3b8; background:rgba(0,0,0,0.35); border-radius:4px; padding:6px; margin-top:6px; max-height:80px; overflow-y:auto; white-space:pre-wrap;">' + escapeHtmlSafe(releaseNotes) + '</div>';

          }



          if (statusMsg) {

            statusMsg.innerHTML = '<div style="display:flex; align-items:center; gap:6px; color:#38bdf8; font-weight:800; font-size:12px;"><span>🚀</span> พบเวอร์ชันใหม่: <strong>' + escapeHtmlSafe(latestTag) + '</strong></div><div style="font-size:10.5px; color:#cbd5e1; margin-top:2px;">' + escapeHtmlSafe(releaseName) + '</div>' + notesHtml;

          }



          if (btnDownload) {

            btnDownload.style.display = "flex";

            btnDownload.innerHTML = '📥 ดาวน์โหลดและอัปเดต (' + escapeHtmlSafe(latestTag) + ')';

          }

        } else {

          const displayVer = "V" + (curVer || "").replace(/^[vV]/, "");

          if (statusMsg) {

            statusMsg.innerHTML = '<div style="color:#10b981; font-weight:700; display:flex; align-items:center; gap:6px;"><span>✅</span> คุณกำลังใช้งานเวอร์ชันล่าสุด (' + escapeHtmlSafe(displayVer) + ')</div>';

          }

        }

      } catch(err) {

        console.error("Check update failed:", err);

        if (statusMsg) {

          statusMsg.innerHTML = '<div style="color:#f59e0b; font-weight:700;">⚠️ ไม่สามารถตรวจสอบการอัปเดตได้</div><div style="font-size:10px; color:#94a3b8; margin-top:3px;">โปรดตรวจสอบการเชื่อมต่ออินเทอร์เน็ต</div>';

        }

      } finally {

        if (btnCheck) {

          btnCheck.disabled = false;

          btnCheck.innerHTML = '🔄 ตรวจสอบอีกครั้ง (Recheck)';

        }

      }

    }



    function startApkDownloadAndUpdate() {

      if (!latestApkReleaseInfo) {

        checkGitHubApkUpdate();

        return;

      }



      let apkAsset = null;

      if (Array.isArray(latestApkReleaseInfo.assets)) {

        apkAsset = latestApkReleaseInfo.assets.find(a => (a.name || "").toLowerCase().endsWith(".apk"));

      }



      const downloadUrl = apkAsset ? apkAsset.browser_download_url : (latestApkReleaseInfo.html_url || "https://github.com/xcute14/RSC-1/releases");

      const fileName = apkAsset ? apkAsset.name : "KCLINK_RSC1.apk";



      const progContainer = document.getElementById("apkDownloadProgressContainer");

      const progBar = document.getElementById("apkDownloadProgressBar");

      const progText = document.getElementById("apkDownloadPercentText");

      const statusText = document.getElementById("apkDownloadStatusText");

      const btnDownload = document.getElementById("btnDownloadApkUpdate");



      if (progContainer) progContainer.style.display = "block";

      if (progBar) progBar.style.width = "0%";

      if (progText) progText.textContent = "0%";

      if (statusText) statusText.textContent = "กำลังเริ่มดาวน์โหลด...";

      if (btnDownload) {

        btnDownload.disabled = true;

        btnDownload.innerHTML = "⏳ กำลังดาวน์โหลด...";

      }



      if (window.NativeBridge && typeof window.NativeBridge.downloadAndInstallApk === "function" && apkAsset) {

        try {

          window.NativeBridge.downloadAndInstallApk(downloadUrl, fileName);

          return;

        } catch(e) {

          console.error("NativeBridge download error, falling back to browser:", e);

        }

      }



      // Fallback

      openExternalUrl(downloadUrl);

      if (statusText) statusText.textContent = "เปิดดาวน์โหลดผ่านเบราว์เซอร์แล้ว";

      if (btnDownload) {

        btnDownload.disabled = false;

        btnDownload.innerHTML = "📥 ดาวน์โหลดอีกครั้ง";

      }

    }



    window.onApkDownloadProgress = function(percent) {

      const progBar = document.getElementById("apkDownloadProgressBar");

      const progText = document.getElementById("apkDownloadPercentText");

      const statusText = document.getElementById("apkDownloadStatusText");

      if (progBar) progBar.style.width = percent + "%";

      if (progText) progText.textContent = percent + "%";

      if (statusText) statusText.textContent = "กำลังดาวน์โหลด... (" + percent + "%)";

    };



    window.onApkDownloadComplete = function() {

      const progBar = document.getElementById("apkDownloadProgressBar");

      const progText = document.getElementById("apkDownloadPercentText");

      const statusText = document.getElementById("apkDownloadStatusText");

      const btnDownload = document.getElementById("btnDownloadApkUpdate");

      if (progBar) progBar.style.width = "100%";

      if (progText) progText.textContent = "100%";

      if (statusText) statusText.textContent = "ดาวน์โหลดเสร็จสิ้น กำลังเปิดตัวติดตั้ง...";

      if (btnDownload) {

        btnDownload.disabled = false;

        btnDownload.innerHTML = "✅ ดาวน์โหลดเสร็จแล้ว";

      }

    };



    window.onApkDownloadError = function(errMsg) {

      const statusText = document.getElementById("apkDownloadStatusText");

      const btnDownload = document.getElementById("btnDownloadApkUpdate");

      if (statusText) statusText.textContent = "เกิดข้อผิดพลาด: " + errMsg;

      if (btnDownload) {

        btnDownload.disabled = false;

        btnDownload.innerHTML = "🔄 ลองดาวน์โหลดใหม่";

      }

    };



    function openGithubReleases() {

      openExternalUrl("https://github.com/xcute14/RSC-1/releases");

    }



    function openGithubFirmware() {

      openExternalUrl("https://github.com/xcute14/RSC-1");

    }



    function openOtaPage() {

      const activeProf = getActiveProfile();

      let host = (activeProf && activeProf.host) || window.location.hostname || "192.168.4.1";

      let port = (activeProf && activeProf.port) || window.location.port || "80";

      let cleanHost = host.replace(/^https?:\/\//i, '').split('/')[0];

      openExternalUrl("http://" + cleanHost + ":" + port + "/update");

    }



    function openBoxSetupPage() {

      openExternalUrl("http://192.168.4.1/setup");

    }



    // Initialize Profiles on Script Load

    loadProfilesFromStorage();



    // ------------------------------------------------------------------------

    // CLOCK TICK

    // ------------------------------------------------------------------------

    function updateClock() {

      const now = new Date();

      const hrs = String(now.getHours()).padStart(2, '0');

      const mins = String(now.getMinutes()).padStart(2, '0');

      const clockEl = document.getElementById("live-clock");

      if (clockEl) clockEl.innerText = `${hrs}:${mins}`;

    }

    setInterval(updateClock, 1000);

    updateClock();



    // ------------------------------------------------------------------------

    // TOP HEADER RIGHT STATUS (ONLINE / OFFLINE) & GLOBAL CONNECTION STATE

    // ------------------------------------------------------------------------

    let isStationConnected = false;



    function updateHeaderConnectionUI(isOnline) {

      isStationConnected = isOnline;

      const badge = document.getElementById("header-conn-badge");

      if (badge) {

        if (isOnline) {

          badge.className = "conn-badge online";

          badge.innerText = "ONLINE";

        } else {

          badge.className = "conn-badge offline";

          badge.innerText = "OFFLINE";

        }

      }

    }



    // ------------------------------------------------------------------------

    // USER AUTHENTICATION (LOGIN / LOGOUT) & MULTI-TAB SESSION ENGINE

    // ------------------------------------------------------------------------

    // Prioritize sessionStorage so two tabs on same PC can have distinct callsigns (USER1 & USER2)

    let myCallsign = sessionStorage.getItem("kclink_callsign") || localStorage.getItem("kclink_callsign") || "";

    let isLoggedIn = false; // Always start in logged-out state on app launch

    if (isLoggedIn && !myCallsign) isLoggedIn = false;



    // List of active stations currently logged in (synced from ESP32-S3)

    let onlineUsers = [];

    if (isLoggedIn && myCallsign) {

      onlineUsers.push(myCallsign);

    }



    function updateOperatorStatus(status) {

      const avatar = document.getElementById("user-avatar-icon");

      const label = document.getElementById("user-status-label");

      const strip = document.getElementById("user-strip");

      if (!avatar || !label) return;



      avatar.classList.remove("offline", "online", "talking");

      label.classList.remove("offline", "standby", "talking");

      if (strip) strip.classList.remove("talking");



      if (status === "TALKING") {

        avatar.classList.add("talking");

        label.classList.add("talking");

        label.innerText = "TALKING";

        if (strip) strip.classList.add("talking");

      } else if (status === "STANDBY") {

        avatar.classList.add("online");

        label.classList.add("standby");

        label.innerText = "STANDBY";

      } else {

        avatar.classList.add("offline");

        label.classList.add("offline");

        label.innerText = "OFFLINE";

      }

    }



    function updateAuthUI() {

      const btnLogin = document.getElementById("btn-login-trigger");

      const btnLogout = document.getElementById("btn-logout-trigger");

      const userStrip = document.getElementById("user-strip");

      const btnPtt = document.getElementById("btn-ptt");

      const pttSubText = document.getElementById("ptt-sub-text");

      const callsignBadge = document.getElementById("my-callsign-display");

      const mainControls = document.getElementById("radio-main-controls");



      if (isLoggedIn && myCallsign) {

        if (btnLogin) btnLogin.style.display = "none";

        if (btnLogout) btnLogout.style.display = "flex";

        if (userStrip) userStrip.classList.add("logged-in");

        if (callsignBadge) {

          callsignBadge.innerText = "";

          callsignBadge.style.display = "none";

        }



        // ปลดล็อกส่วนที่ 3, 4, 5 ให้แสดงผลสีสันและใช้งานได้ตามปกติ

        if (mainControls) mainControls.classList.remove("locked");



        updateOperatorStatus(isTxActive ? "TALKING" : "STANDBY");



        // Unlock PTT

        if (btnPtt) {

          btnPtt.classList.remove("locked");

          const pttLbl = document.getElementById("ptt-main-label");
          if (pttLbl) pttLbl.innerText = "PTT";

        }

        updatePttKeyUI();

        updateHeaderConnectionUI(true);



        if (typeof currentTheme !== "undefined" && (currentTheme === "scope" || currentTheme === "theme2")) {

          if (typeof startScopeAnimation === "function") startScopeAnimation();

        }

      } else {

        if (btnLogin) btnLogin.style.display = "flex";

        if (btnLogout) btnLogout.style.display = "none";

        if (userStrip) userStrip.classList.remove("logged-in");

        if (callsignBadge) callsignBadge.style.display = "none";



        // ล็อกส่วนที่ 3, 4, 5 ให้เป็นสีเทาและกดแก้ไขอะไรไม่ได้

        if (mainControls) mainControls.classList.add("locked");



        updateOperatorStatus("OFFLINE");



        // Lock PTT

        if (btnPtt) {

          btnPtt.classList.add("locked");

          const pttLbl = document.getElementById("ptt-main-label");
          if (pttLbl) pttLbl.innerText = "PTT";

        }

        if (pttSubText) pttSubText.innerText = "เข้าสู่ระบบที่ด้านบนเพื่อเปิดใช้งานสถานี";

        updateHeaderConnectionUI(false);



        // รีเซ็ตสถานะภาครับและหยุดการเคลื่อนไหวของ Theme 2 ทั้งหมด

        isRxActive = false;

        isTxActive = false;

        if (typeof setSMeter === "function") setSMeter(0);

        const cBusy = document.getElementById("c-tag-busy");

        const cTx = document.getElementById("c-tag-tx");

        const sBusy = document.getElementById("badge-busy");

        const sTx = document.getElementById("badge-tx");

        const spkText = document.getElementById("current-speaker-text");

        if (cBusy) cBusy.classList.remove("active");

        if (cTx) cTx.classList.remove("active");

        if (sBusy) sBusy.classList.remove("active");

        if (sTx) sTx.classList.remove("active");

        if (spkText) spkText.innerText = "(RadioSTB)";



        if (typeof stopScopeAnimation === "function") stopScopeAnimation();

        if (typeof renderStaticScope === "function") renderStaticScope();

      }

      updateActiveLinkBadgeUI();

    }



    // ------------------------------------------------------------------------

    // CONNECTION VERIFICATION ENGINE (DUAL-MODE: NATIVE TCP SOCKET & BROWSER WS)

    // ------------------------------------------------------------------------

    async function checkStationConnection(host, port) {

      if (!host || !host.trim()) {

        return { ok: false, error: "กรุณาระบุชื่อ DDNS Host หรือ IP ปลายทาง" };

      }

      const cleanHost = host.replace(/^https?:\/\//i, '').replace(/^wss?:\/\//i, '').trim().split('/')[0];

      const targetPort = String(port || "80").trim();



      // Mode 1: Android Native Bridge (High-speed TCP socket test via Kotlin)

      if (window.NativeBridge && typeof window.NativeBridge.testConnection === "function") {

        await new Promise(r => setTimeout(r, 60)); // Yield to allow browser to render UI

        try {

          const res = window.NativeBridge.testConnection(cleanHost, targetPort);

          if (res === "OK") {

            return { ok: true };

          } else {

            return { ok: false, error: res };

          }

        } catch(err) {

          return { ok: false, error: err.message || "เกิดข้อผิดพลาดในการเชื่อมต่อ Native" };

        }

      }



      // Mode 2: Standard Web Browser (WebSocket test to target)

      return new Promise((resolve) => {

        let isDone = false;

        let testWs = null;



        const timer = setTimeout(() => {

          if (!isDone) {

            isDone = true;

            if (testWs) { try { testWs.close(); } catch(e){} }

            resolve({

              ok: false,

              error: `หมดเวลาเชื่อมต่อ (Timeout 4s) ไม่สามารถติดต่อ ${cleanHost}:${targetPort} ได้`

            });

          }

        }, 4000);



        try {

          const wsProtocol = window.location.protocol === "https:" ? "wss:" : "ws:";

          testWs = new WebSocket(`${wsProtocol}//${cleanHost}:${targetPort}/ws`);

          testWs.onopen = () => {

            if (!isDone) {

              isDone = true;

              clearTimeout(timer);

              try { testWs.close(); } catch(e){}

              resolve({ ok: true });

            }

          };

          testWs.onerror = () => {

            if (!isDone) {

              isDone = true;

              clearTimeout(timer);

              try { testWs.close(); } catch(e){}

              resolve({

                ok: false,

                error: `การเชื่อมต่อถูกปฏิเสธ (Connection Refused) พอร์ต ${targetPort} ปิดอยู่ หรือไม่ตรงกับกล่อง`

              });

            }

          };

        } catch(e) {

          clearTimeout(timer);

          resolve({ ok: false, error: e.message || "ไม่สามารถเริ่มการเชื่อมต่อได้" });

        }

      });

    }



    function showConnErrorModal(msg) {

      const modal = document.getElementById("conn-error-modal");

      const msgBox = document.getElementById("conn-error-modal-msg");

      if (msgBox && msg) {

        msgBox.innerHTML = msg;

      }

      if (modal) modal.classList.add("open");

    }



    function closeConnErrorModal() {

      const modal = document.getElementById("conn-error-modal");

      if (modal) modal.classList.remove("open");

    }



    function openLoginModal(hintMsg) {

      handleDirectLogin();

    }



    function closeLoginModal() {

      closeConnErrorModal();

    }



    function handleLoginSubmit() {

      handleDirectLogin();

    }



    async function handleDirectLogin() {

      loadProfilesFromStorage();

      const activeProf = getActiveProfile();

      let callsign = (localStorage.getItem("kclink_callsign") || (activeProf ? activeProf.user : "") || myCallsign || "").trim().toUpperCase();

      let targetHost = (activeProf ? activeProf.host : "") || (localStorage.getItem("kclink_ddns_host") || "").trim();

      let targetPort = (activeProf ? activeProf.port : "") || (localStorage.getItem("kclink_ddns_port") || "").trim() || "80";



      // If running inside browser (not file:// and not native android) and DDNS not set, fallback to current host

      if (!targetHost && window.location.hostname && window.location.protocol !== "file:" && !window.NativeBridge) {

        targetHost = window.location.hostname;

        targetPort = window.location.port || "80";

      }



      if (!callsign || !targetHost) {

        showConnErrorModal("ไม่สามารถเชื่อมต่อได้<br><br>กรุณาระบุ Server (Host/IP) และระบุ User ในเมนูตั้งค่า ⚙️");

        return;

      }



      const btnLogin = document.getElementById("btn-login-trigger");

      if (btnLogin) {

        btnLogin.disabled = true;

        btnLogin.innerHTML = `<span>⏳ กำลังเชื่อมต่อ...</span>`;

      }

      showToast(`⏳ กำลังตรวจสอบการเชื่อมต่อไปยัง ${targetHost}:${targetPort}...`, 3000);



      const testRes = await checkStationConnection(targetHost, targetPort);



      if (!testRes.ok) {

        if (btnLogin) {

          btnLogin.disabled = false;

          btnLogin.innerHTML = `<span>🔑 เข้าสู่ระบบ</span>`;

        }

        showConnErrorModal(

          `ไม่สามารถเชื่อมต่อไปยัง <b>${targetHost}:${targetPort}</b> ได้<br>` +

          `<span style="color:#f87171; font-size:11px;">สาเหตุ: ${testRes.error}</span><br><br>` +

          `กรุณาตรวจสอบการเปิดเครื่องวิทยุ/กล่องสถานี หรือเลือก Server ให้ถูกต้องในเมนูตั้งค่า ⚙️`

        );

        return;

      }



      // Connection verified successfully!

      // ระบบวิทยุสื่อสาร/POC รองรับการ Reconnect ของสถานีเดิมได้ทันที โดยฝั่ง Server จะเคลียร์ Session เก่าให้อัตโนมัติ



      if (btnLogin) {

        btnLogin.disabled = false;

        btnLogin.innerHTML = `<span>🔑 เข้าสู่ระบบ</span>`;

      }



      myCallsign = callsign;

      isLoggedIn = true;

      sessionStorage.setItem("kclink_callsign", myCallsign);

      sessionStorage.setItem("kclink_logged_in", "true");

      localStorage.setItem("kclink_callsign", myCallsign);

      localStorage.setItem("kclink_logged_in", "true");

      localStorage.setItem("kclink_ddns_host", targetHost);

      localStorage.setItem("kclink_ddns_port", targetPort);

      cachedCamBaseUrl = null;

      // ตรวจสอบตำแหน่งช่องปัจจุบันและตาราง Memory จากกล่องสถานีก่อนแสดงผล เพื่อให้หน้าจอแสดงผลได้ถูกต้อง 100%
      try {
        await syncMemoryChannelsFromStation(true);
      } catch (err) {
        console.warn("[LOGIN] Error syncing current channel:", err);
      }

      syncSecurityCodeToNative();

      if (window.NativeBridge && typeof window.NativeBridge.setLoginState === "function") {

        window.NativeBridge.setLoginState(true, myCallsign);

      }



      if (!onlineUsers.includes(myCallsign)) {

        onlineUsers.unshift(myCallsign);

      }



      updateAuthUI();

      renderOnlineUsers();

      closeConnErrorModal();



      if (typeof currentTheme !== "undefined" && (currentTheme === "scope" || currentTheme === "theme2")) {

        if (typeof startScopeAnimation === "function") startScopeAnimation();

      }



      // Connect to Gateway Socket with target and callsign

      connectGateway(targetHost, targetPort);



      showToast(`✓ เชื่อมต่อสำเร็จ! เข้าสู่ระบบในนาม ${myCallsign} (${targetHost}:${targetPort})`, 3500);



      // Initialize microphone automatically

      setTimeout(() => initMicrophone(false), 200);

    }



    function handleLogout() {

      // 1. เปิด Popup "กำลังออกจากระบบ" ที่เป็นทางการ สวยงาม ทันที (ไม่ต้อง confirm ให้ตอบซ้ำอีก)

      const modal = document.getElementById("logout-progress-modal");

      const userTag = document.getElementById("logout-modal-user");

      if (userTag) {

        userTag.innerText = myCallsign || "สถานี";

      }

      if (modal) {

        // รีเซ็ตแอนิเมชันของแถบ progress

        const pBar = modal.querySelector(".logout-bar-progress");

        if (pBar) {

          pBar.style.animation = "none";

          pBar.offsetHeight; // trigger reflow

          pBar.style.animation = null;

        }

        modal.classList.add("open");

      }



      // 2. สั่งออกจากระบบและตัดการเชื่อมต่อทันที

      const exitingUser = myCallsign;

      if (ws && ws.readyState === WebSocket.OPEN) {

        try {

          ws.send(JSON.stringify({ type: "USER_LOGOUT", user: exitingUser }));

          ws.close(1000, "User Logout");

        } catch(e) {}

      }

      ws = null;

      if (window.NativeBridge) {

        try {

          window.NativeBridge.disconnectGateway();

          if (typeof window.NativeBridge.setLoginState === "function") {

            window.NativeBridge.setLoginState(false, "");

          }

        } catch(e) {}

      }

      onlineUsers = [];

      isLoggedIn = false;

      sessionStorage.removeItem("kclink_callsign");

      sessionStorage.setItem("kclink_logged_in", "false");

      localStorage.setItem("kclink_logged_in", "false");



      if (typeof stopScopeAnimation === "function") stopScopeAnimation();

      if (typeof renderStaticScope === "function") renderStaticScope();

      if (typeof setSMeter === "function") setSMeter(0);



      updateAuthUI();

      renderOnlineUsers();



      const pill = document.getElementById("conn-pill");

      if (pill) {

        pill.style.background = "rgba(127, 29, 29, 0.7)";

        pill.style.borderColor = "#ef4444";

        pill.style.color = "#fca5a5";

        document.getElementById("conn-text").innerText = "OFFLINE";

      }



      // 3. แสดง Popup อย่างเป็นทางการไว้สักครู่ (~900ms) แล้วปิดอัตโนมัติ โดยที่ผู้ใช้ไม่ต้องกดตอบอะไรอีก

      setTimeout(() => {

        if (modal) {

          modal.classList.remove("open");

        }

        showToast(`✓ ออกจากระบบสถานี (${exitingUser || "สำเร็จ"}) เรียบร้อยแล้ว`, 2500);

      }, 950);

    }



    

    function handleExitApp() {

      // 1. เปิด Popup "กำลังปิดโปรแกรม..." ทันที

      const modal = document.getElementById("exit-progress-modal");

      if (modal) {

        const pBar = modal.querySelector(".logout-bar-progress");

        if (pBar) {

          pBar.style.animation = "none";

          pBar.offsetHeight;

          pBar.style.animation = null;

        }

        modal.classList.add("open");

      }



      // 2. ออกจากการเชื่อมต่อโปรแกรมอัตโนมัติ: เคลียร์สถานะการล็อกอินทั้งหมด

      const exitingUser = myCallsign;

      isLoggedIn = false;

      onlineUsers = [];

      sessionStorage.removeItem("kclink_callsign");

      sessionStorage.setItem("kclink_logged_in", "false");

      localStorage.setItem("kclink_logged_in", "false");

      localStorage.setItem("kclink_require_relogin", "true");

      renderOnlineUsers();



      // 3. แจ้ง Server USER_LOGOUT และตัดการเชื่อมต่อ Gateway / Socket วิทยุ

      try {

        if (window.NativeBridge) {

          if (typeof window.NativeBridge.setLoginState === "function") {

            window.NativeBridge.setLoginState(false, "");

          }

          if (typeof window.NativeBridge.disconnectGateway === "function") {

            window.NativeBridge.disconnectGateway();

          }

        }

        if (ws && ws.readyState === WebSocket.OPEN) {

          ws.send(JSON.stringify({ type: "USER_LOGOUT", user: exitingUser || "POC" }));

          ws.close();

        }

      } catch(e) {}

      ws = null;



      // 4. รีเซ็ตสถานะหน้าจอเป็น OFFLINE

      updateAuthUI();

      if (typeof stopScopeAnimation === "function") stopScopeAnimation();

      if (typeof renderStaticScope === "function") renderStaticScope();

      if (typeof setSMeter === "function") setSMeter(0);



      // 5. ปิดโปรแกรมและ Kill Process ของ Android ให้สนิท

      setTimeout(() => {

        if (window.NativeBridge && typeof window.NativeBridge.exitApp === "function") {

          window.NativeBridge.exitApp();

        } else {

          window.close();

          window.location.href = "about:blank";

        }

      }, 500);

    }



    function renderOnlineUsers(activeSpeaker) {

      const container = document.getElementById("active-users-list");

      const countElem = document.getElementById("active-user-count");

      if (!container) return;



      // เมื่อออกจากระบบ หรือยังไม่ได้ล็อกอิน จะต้องไม่แสดงรายชื่อสถานีใดๆ ในระบบ

      if (!isLoggedIn) {

        onlineUsers = [];

        if (countElem) {

          countElem.innerText = "0 สถานี";

        }

        container.innerHTML = `<span style="font-size:12px; color:#64748b; font-style:italic; padding:6px 10px;">ยังไม่มีสถานีออนไลน์ในขณะนี้</span>`;

        return;

      }



      // Automatically ensure active speaker is in onlineUsers if transmitting

      if (activeSpeaker && activeSpeaker !== "Radio" && !onlineUsers.includes(activeSpeaker)) {

        onlineUsers.push(activeSpeaker);

      }



      if (countElem) {

        countElem.innerText = `${onlineUsers.length} สถานี`;

      }



      if (onlineUsers.length === 0) {

        container.innerHTML = `<span style="font-size:12px; color:#64748b; font-style:italic; padding:6px 10px;">ยังไม่มีสถานีออนไลน์ในขณะนี้</span>`;

        return;

      }



      // Remove placeholder message if present

      const placeholder = container.querySelector("span[style*='font-style:italic']");

      if (placeholder) placeholder.remove();



      // Collect existing user chips for smooth in-place update (prevents DOM flicker)

      const existingChips = {};

      Array.from(container.querySelectorAll(".user-chip")).forEach(chip => {

        const u = chip.dataset.user;

        if (u) {

          if (!onlineUsers.includes(u)) {

            chip.remove();

          } else {

            existingChips[u] = chip;

          }

        }

      });



      // Update or create chips in order

      onlineUsers.forEach(user => {

        const isMe = (user === myCallsign);

        const isSpeaking = (activeSpeaker && activeSpeaker === user);



        let chip = existingChips[user];

        if (!chip) {

          chip = document.createElement("div");

          chip.className = "user-chip";

          chip.dataset.user = user;

          const dot = document.createElement("div");

          dot.className = "user-status-dot";

          const textSpan = document.createElement("span");

          textSpan.className = "user-chip-text";

          chip.appendChild(dot);

          chip.appendChild(textSpan);

          container.appendChild(chip);

        }



        if (isSpeaking) {

          chip.style.borderColor = "#38bdf8";

          chip.style.boxShadow = "0 0 10px rgba(56, 189, 248, 0.35)";

        } else if (isMe) {

          chip.style.borderColor = "#38bdf8";

          chip.style.boxShadow = "0 0 8px rgba(56, 189, 248, 0.2)";

        } else {

          chip.style.borderColor = "rgba(255, 255, 255, 0.12)";

          chip.style.boxShadow = "none";

        }



        const dot = chip.querySelector(".user-status-dot");

        if (dot) {

          const targetDotClass = isSpeaking ? "user-status-dot speaking" : "user-status-dot";

          if (dot.className !== targetDotClass) dot.className = targetDotClass;

        }



        const textSpan = chip.querySelector(".user-chip-text") || chip.querySelector(".user-chip-name") || chip.querySelector("span");

        if (textSpan) {

          let targetHtml = "";

          const nameClass = isMe ? "user-chip-name is-me" : "user-chip-name";

          if (isSpeaking) {

            targetHtml = `<b class="${nameClass}">${user}</b> <span class="user-chip-status speaking">(กำลังออกอากาศ...)</span>`;

          } else {

            targetHtml = `<b class="${nameClass}">${user}</b> <span class="user-chip-status standby">(สแตนด์บาย)</span>`;

          }

          if (textSpan.innerHTML !== targetHtml) {

            textSpan.innerHTML = targetHtml;

          }

        }

      });

    }



    // ------------------------------------------------------------------------

    // THEME SELECTION & VIEWPORT SWITCHER (SECTION 3.1 & 3.2)

    // ------------------------------------------------------------------------

    let currentTheme = localStorage.getItem("kclink_theme") || "classic"; // "classic" (THEME 1) or "scope" (THEME 2)



    function toggleTheme() {

      if (typeof isRealScreenActive !== "undefined" && isRealScreenActive) {

        stopRealScreenMode("สลับกลับหน้าจอกราฟิก");

      }

      const nextTheme = (currentTheme === "scope" || currentTheme === "theme2") ? "classic" : "scope";

      applyTheme(nextTheme);

    }



    function applyTheme(theme) {

      if (theme !== "scope" && theme !== "theme2") {

        theme = "classic";

      }

      currentTheme = theme;

      localStorage.setItem("kclink_theme", theme);



      const screenTheme1 = document.getElementById("screen-theme-1");

      const screenTheme2 = document.getElementById("screen-theme-2");

      const screenRealCam = document.getElementById("screen-real-cam");

      const colorPicker = document.getElementById("theme1-color-picker");

      const toggleLabel = document.getElementById("theme-toggle-label");

      const toggleBtn = document.getElementById("btn-theme-toggle");

      const selTheme = document.getElementById("sel-theme");

      if (selTheme) selTheme.value = theme;



      // หากกำลังเปิดโหมด "แสดงจอจริง" อยู่ ให้คงหน้าจอกล้องไว้จนกว่าจะกดปิด

      if (typeof isRealScreenActive !== "undefined" && isRealScreenActive) {

        if (screenTheme1) screenTheme1.style.display = "none";

        if (screenTheme2) screenTheme2.style.display = "none";

        if (screenRealCam) screenRealCam.style.display = "block";

        return;

      }

      if (screenRealCam) screenRealCam.style.display = "none";



      if (theme === "scope" || theme === "theme2") {

        // THEME 2 active: IC-9700 Waterfall & Scope

        if (screenTheme1) screenTheme1.style.display = "none";

        if (screenTheme2) screenTheme2.style.display = "block";

        if (colorPicker) colorPicker.style.display = "none";

        if (toggleLabel) toggleLabel.innerText = "THEME 2";

        if (toggleBtn) {

          toggleBtn.classList.add("theme-2-active");

        }

        if (isLoggedIn) {

          startScopeAnimation();

        } else {

          stopScopeAnimation();

          renderStaticScope();

        }

      } else {

        // THEME 1 active: Classic LCD Amber/Green

        if (screenTheme1) screenTheme1.style.display = "block";

        if (screenTheme2) screenTheme2.style.display = "none";

        if (colorPicker) colorPicker.style.display = "flex";

        if (toggleLabel) toggleLabel.innerText = "THEME 1";

        if (toggleBtn) {

          toggleBtn.classList.remove("theme-2-active");

        }

        stopScopeAnimation();

      }

      updateActiveLinkBadgeUI();

    }



    function onThemeSelectChange() {

      const selTheme = document.getElementById("sel-theme");

      if (selTheme) applyTheme(selTheme.value);

    }



    // LCD Color for Classic Theme (Amber, Green, Blue, Red)

    function setLcdColor(color) {

      const lcd = document.getElementById("lcd-screen");

      if (!lcd) return;

      lcd.classList.remove("amber", "green", "blue", "red");

      if (color === "green") {

        lcd.classList.add("green");

      } else if (color === "blue") {

        lcd.classList.add("blue");

      } else if (color === "red") {

        lcd.classList.add("red");

      } else {

        lcd.classList.add("amber");

        color = "amber";

      }



      // Highlight active color circle

      document.querySelectorAll(".color-picker-circles .btn-color").forEach(function(b) {

        b.classList.remove("active");

      });

      const activeBtn = document.getElementById("btn-color-" + color);

      if (activeBtn) activeBtn.classList.add("active");



      localStorage.setItem("kclink_lcd_color", color);

    }

    const savedLcdColor = localStorage.getItem("kclink_lcd_color") || "amber";

    if (savedLcdColor) setLcdColor(savedLcdColor);



    // ------------------------------------------------------------------------

    // CONFIGURATION STATE (TONES, KEY CAPTURE)

    // ------------------------------------------------------------------------

    let pttStartTone = localStorage.getItem("kclink_start_tone") || "zello_start";

    let pttEndTone = localStorage.getItem("kclink_end_tone") || "squelch_tail";

    let customStartAudio = localStorage.getItem("kclink_custom_start") || null;

    let customEndAudio = localStorage.getItem("kclink_custom_end") || null;



    // Immediately sync DOM dropdown values to saved preferences

    const _initStartTone = document.getElementById("sel-start-tone");

    if (_initStartTone) _initStartTone.value = pttStartTone;

    const _initEndTone = document.getElementById("sel-end-tone");

    if (_initEndTone) _initEndTone.value = pttEndTone;



    let useHardwarePtt = localStorage.getItem("kclink_use_hw_ptt") !== "false";

    let pttKeyCode = localStorage.getItem("kclink_ptt_code") || "AudioVolumeDown";

    let pttKeyName = localStorage.getItem("kclink_ptt_key") || "VolumeDown";

    let pttKeyLabel = localStorage.getItem("kclink_ptt_label") || "ปุ่มลดเสียง (Volume Down)";



    // Audio Pre-Amp & Gain Boost State

    audioMicGain = parseFloat(localStorage.getItem("kclink_mic_gain") || "1.0");

    audioSpeakerGain = parseFloat(localStorage.getItem("kclink_speaker_gain") || "1.5");

    audioAgcEnabled = localStorage.getItem("kclink_audio_agc") !== "false";
    txNoiseFilterEnabled = localStorage.getItem("kclink_tx_noise_filter") !== "false";



    function updateAudioGainBadges() {

      const micBadge = document.getElementById("mic-gain-badge");

      if (micBadge) {

        const percent = Math.round(audioMicGain * 100);

        const db = (20 * Math.log10(audioMicGain)).toFixed(1);

        micBadge.innerText = `${percent}% (+${db}dB)`;

      }

      const spkBadge = document.getElementById("speaker-gain-badge");

      if (spkBadge) {

        const percent = Math.round(audioSpeakerGain * 100);

        const db = (20 * Math.log10(audioSpeakerGain)).toFixed(1);

        spkBadge.innerText = `${percent}% (+${db}dB)`;

      }

    }



    function onAudioGainChange() {

      const selMicGain = document.getElementById("sel-mic-gain");

      if (selMicGain) audioMicGain = parseFloat(selMicGain.value) || 2.0;

      const selSpkGain = document.getElementById("sel-speaker-gain");

      if (selSpkGain) audioSpeakerGain = parseFloat(selSpkGain.value) || 1.5;

      const chkAgc = document.getElementById("chk-audio-agc");

      if (chkAgc) audioAgcEnabled = chkAgc.checked;
      const chkTxNf = document.getElementById("chk-tx-noise-filter");
      if (chkTxNf) txNoiseFilterEnabled = chkTxNf.checked;
      localStorage.setItem("kclink_tx_noise_filter", txNoiseFilterEnabled ? "true" : "false");



      updateAudioGainBadges();

      applyAudioGains();

    }



    let voxConfigDirty = false;

    function onVoxSensChange() {
      voxConfigDirty = true;

      const sel = document.getElementById("sel-vox-sens");

      const selHang = document.getElementById("sel-vox-hang");

      const thresh = sel ? (parseInt(sel.value, 10) || 200) : 200;

      const hang = selHang ? (parseInt(selHang.value, 10) || 200) : 200;

      localStorage.setItem("kclink_vox_threshold", thresh);

      localStorage.setItem("kclink_vox_hang", hang);

      const badge = document.getElementById("vox-sens-badge");

      if (badge && sel && sel.selectedIndex >= 0) badge.innerText = sel.options[sel.selectedIndex].text.split(" - ")[0];

      const badgeHang = document.getElementById("vox-hang-badge");

      if (badgeHang && selHang && selHang.selectedIndex >= 0) badgeHang.innerText = selHang.options[selHang.selectedIndex].text.split(" - ")[0];

      sendVoxConfig(thresh, hang);

    }



    function playTotAlertTone() {
      try {
        const Ctx = window.AudioContext || window.webkitAudioContext;
        if (!Ctx) return;
        const ctx = (typeof audioCtx !== "undefined" && audioCtx) ? audioCtx : new Ctx();
        if (ctx.state === "suspended") ctx.resume().catch(() => {});
        const freqs = [960, 720, 520];
        freqs.forEach((f, idx) => {
          const t0 = ctx.currentTime + idx * 0.22;
          const osc = ctx.createOscillator();
          const gain = ctx.createGain();
          osc.type = "triangle";
          osc.frequency.setValueAtTime(f, t0);
          gain.gain.setValueAtTime(0.001, t0);
          gain.gain.exponentialRampToValueAtTime(0.28, t0 + 0.02);
          gain.gain.exponentialRampToValueAtTime(0.001, t0 + 0.17);
          osc.connect(gain);
          gain.connect(ctx.destination);
          osc.start(t0);
          osc.stop(t0 + 0.18);
        });
      } catch(e) {}
    }

    function sendTotConfig(totSec) {
      const msg = JSON.stringify({ type: "SET_TOT", tot_sec: totSec });
      if (ws && ws.readyState === WebSocket.OPEN) {
        ws.send(msg);
      }
      if (window.NativeBridge && typeof window.NativeBridge.sendWsCommand === "function") {
        try {
          window.NativeBridge.sendWsCommand(msg);
        } catch(e) {}
      }
    }

    function onTotSettingChange() {
      const sel = document.getElementById("sel-ptt-tot");
      if (!sel) return;
      const val = parseInt(sel.value, 10) || 0;
      localStorage.setItem("kclink_ptt_tot_sec", String(val));
      sendTotConfig(val);
      const label = sel.options[sel.selectedIndex] ? sel.options[sel.selectedIndex].text : `${val} วินาที`;
      showToast(`⏱️ บันทึก TOT: ${label}`, 2000);
    }

    function sendVoxConfig(thresh, hang) {

      const msg = JSON.stringify({ type: "SET_VOX", threshold: thresh, hang: hang });

      if (ws && ws.readyState === WebSocket.OPEN) {

        ws.send(msg);

      }

      if (window.NativeBridge && typeof window.NativeBridge.sendWsCommand === "function") {

        try {

          window.NativeBridge.sendWsCommand(msg);

        } catch(e) {}

      }

    }



    function applyAudioGains() {

      try {

        if (rxGainNode && rxGainNode.gain) {

          rxGainNode.gain.value = audioSpeakerGain;

        }

      } catch(e) {

        console.warn("Apply speaker gain error:", e);

      }

      if (window.NativeBridge && typeof window.NativeBridge.setAudioGains === "function") {

        try {

          window.NativeBridge.setAudioGains(audioMicGain, audioSpeakerGain, audioAgcEnabled, audioAgcEnabled);
          if (typeof window.NativeBridge.setTxNoiseFilter === "function") window.NativeBridge.setTxNoiseFilter(txNoiseFilterEnabled);

        } catch(e) {

          console.error("NativeBridge.setAudioGains failed", e);

        }

      }

    }



    // ==========================================
    // 🎛️ 3-Band Slider Equalizer Management
    // ==========================================
    let audioRxEqPreset = localStorage.getItem("kclink_rx_preset") || "crisp";
    let audioRxBass = parseInt(localStorage.getItem("kclink_rx_bass") || "-4", 10);
    let audioRxMid = parseInt(localStorage.getItem("kclink_rx_mid") || "2", 10);
    let audioRxTreble = parseInt(localStorage.getItem("kclink_rx_treble") || "4", 10);

    let audioTxEqPreset = localStorage.getItem("kclink_tx_preset") || "punchy";
    let audioTxBass = parseInt(localStorage.getItem("kclink_tx_bass") || "-5", 10);
    let audioTxMid = parseInt(localStorage.getItem("kclink_tx_mid") || "3", 10);
    let audioTxTreble = parseInt(localStorage.getItem("kclink_tx_treble") || "4", 10);
    let audioTxLimiter = (localStorage.getItem("kclink_tx_limiter") !== "false");

    function formatDbText(val) {
      if (val > 0) return `+${val} dB`;
      if (val === 0) return "0 dB (Flat)";
      return `${val} dB`;
    }

    function updateRxEqReadouts() {
      const bEl = document.getElementById("rx-bass-val");
      if (bEl) bEl.innerText = formatDbText(audioRxBass);
      const mEl = document.getElementById("rx-mid-val");
      if (mEl) mEl.innerText = formatDbText(audioRxMid);
      const tEl = document.getElementById("rx-treble-val");
      if (tEl) tEl.innerText = formatDbText(audioRxTreble);

      const badge = document.getElementById("rx-eq-badge");
      if (badge) {
        if (audioRxEqPreset === "crisp") badge.innerText = "เสียงใส คมชัด";
        else if (audioRxEqPreset === "flat") badge.innerText = "Flat (0 dB)";
        else if (audioRxEqPreset === "warm") badge.innerText = "นุ่มตัดซ่า (Warm)";
        else if (audioRxEqPreset === "vocal") badge.innerText = "เน้นเสียงพูดพุ่ง";
        else badge.innerText = "กำหนดเอง (Custom)";
      }
    }

    function updateTxEqReadouts() {
      const bEl = document.getElementById("tx-bass-val");
      if (bEl) bEl.innerText = formatDbText(audioTxBass);
      const mEl = document.getElementById("tx-mid-val");
      if (mEl) mEl.innerText = formatDbText(audioTxMid);
      const tEl = document.getElementById("tx-treble-val");
      if (tEl) tEl.innerText = formatDbText(audioTxTreble);

      const badge = document.getElementById("tx-eq-badge");
      if (badge) {
        if (audioTxEqPreset === "punchy") badge.innerText = "วิทยุคมชัด พุ่ง";
        else if (audioTxEqPreset === "natural") badge.innerText = "เสียงธรรมชาติ";
        else if (audioTxEqPreset === "windcut") badge.innerText = "ตัดเสียงลมหนัก";
        else if (audioTxEqPreset === "flat") badge.innerText = "Flat (0 dB)";
        else badge.innerText = "กำหนดเอง (Custom)";
      }
    }

    function onRxEqSliderChange() {
      const sB = document.getElementById("slider-rx-bass");
      const sM = document.getElementById("slider-rx-mid");
      const sT = document.getElementById("slider-rx-treble");
      if (sB) audioRxBass = parseInt(sB.value, 10);
      if (sM) audioRxMid = parseInt(sM.value, 10);
      if (sT) audioRxTreble = parseInt(sT.value, 10);

      audioRxEqPreset = "custom";
      const sel = document.getElementById("sel-rx-eq-preset");
      if (sel) sel.value = "custom";

      updateRxEqReadouts();
      saveAudioToneSettings();
      sendAudioToneConfig();
    }

    function onTxEqSliderChange() {
      const sB = document.getElementById("slider-tx-bass");
      const sM = document.getElementById("slider-tx-mid");
      const sT = document.getElementById("slider-tx-treble");
      const chkLm = document.getElementById("chk-tx-limiter");
      if (sB) audioTxBass = parseInt(sB.value, 10);
      if (sM) audioTxMid = parseInt(sM.value, 10);
      if (sT) audioTxTreble = parseInt(sT.value, 10);
      if (chkLm) audioTxLimiter = chkLm.checked;

      audioTxEqPreset = "custom";
      const sel = document.getElementById("sel-tx-eq-preset");
      if (sel) sel.value = "custom";

      updateTxEqReadouts();
      saveAudioToneSettings();
      sendAudioToneConfig();
    }

    function onRxEqPresetChange() {
      const sel = document.getElementById("sel-rx-eq-preset");
      if (!sel) return;
      audioRxEqPreset = sel.value;
      if (audioRxEqPreset === "crisp") {
        audioRxBass = -4; audioRxMid = 2; audioRxTreble = 4;
      } else if (audioRxEqPreset === "flat") {
        audioRxBass = 0; audioRxMid = 0; audioRxTreble = 0;
      } else if (audioRxEqPreset === "warm") {
        audioRxBass = 1; audioRxMid = 1; audioRxTreble = -4;
      } else if (audioRxEqPreset === "vocal") {
        audioRxBass = -3; audioRxMid = 5; audioRxTreble = 2;
      }
      syncRxEqSliders();
      updateRxEqReadouts();
      saveAudioToneSettings();
      sendAudioToneConfig();
    }

    function onTxEqPresetChange() {
      const sel = document.getElementById("sel-tx-eq-preset");
      if (!sel) return;
      audioTxEqPreset = sel.value;
      if (audioTxEqPreset === "punchy") {
        audioTxBass = -5; audioTxMid = 3; audioTxTreble = 4; audioTxLimiter = true;
      } else if (audioTxEqPreset === "natural") {
        audioTxBass = -2; audioTxMid = 1; audioTxTreble = 1; audioTxLimiter = true;
      } else if (audioTxEqPreset === "windcut") {
        audioTxBass = -8; audioTxMid = 2; audioTxTreble = 3; audioTxLimiter = true;
      } else if (audioTxEqPreset === "flat") {
        audioTxBass = 0; audioTxMid = 0; audioTxTreble = 0; audioTxLimiter = false;
      }
      syncTxEqSliders();
      updateTxEqReadouts();
      saveAudioToneSettings();
      sendAudioToneConfig();
    }

    function resetRxEqFlat() {
      audioRxEqPreset = "flat";
      audioRxBass = 0; audioRxMid = 0; audioRxTreble = 0;
      const sel = document.getElementById("sel-rx-eq-preset");
      if (sel) sel.value = "flat";
      syncRxEqSliders();
      updateRxEqReadouts();
      saveAudioToneSettings();
      sendAudioToneConfig();
    }

    function resetTxEqFlat() {
      audioTxEqPreset = "flat";
      audioTxBass = 0; audioTxMid = 0; audioTxTreble = 0;
      const sel = document.getElementById("sel-tx-eq-preset");
      if (sel) sel.value = "flat";
      syncTxEqSliders();
      updateTxEqReadouts();
      saveAudioToneSettings();
      sendAudioToneConfig();
    }

    function syncRxEqSliders() {
      const sB = document.getElementById("slider-rx-bass");
      if (sB) sB.value = audioRxBass;
      const sM = document.getElementById("slider-rx-mid");
      if (sM) sM.value = audioRxMid;
      const sT = document.getElementById("slider-rx-treble");
      if (sT) sT.value = audioRxTreble;
      const sel = document.getElementById("sel-rx-eq-preset");
      if (sel) sel.value = audioRxEqPreset;
    }

    function syncTxEqSliders() {
      const sB = document.getElementById("slider-tx-bass");
      if (sB) sB.value = audioTxBass;
      const sM = document.getElementById("slider-tx-mid");
      if (sM) sM.value = audioTxMid;
      const sT = document.getElementById("slider-tx-treble");
      if (sT) sT.value = audioTxTreble;
      const chkLm = document.getElementById("chk-tx-limiter");
      if (chkLm) chkLm.checked = audioTxLimiter;
      const sel = document.getElementById("sel-tx-eq-preset");
      if (sel) sel.value = audioTxEqPreset;
    }

    function syncAudioToneUI() {
      syncRxEqSliders();
      updateRxEqReadouts();
      syncTxEqSliders();
      updateTxEqReadouts();
    }

    function saveAudioToneSettings() {
      localStorage.setItem("kclink_rx_preset", audioRxEqPreset);
      localStorage.setItem("kclink_rx_bass", audioRxBass.toString());
      localStorage.setItem("kclink_rx_mid", audioRxMid.toString());
      localStorage.setItem("kclink_rx_treble", audioRxTreble.toString());

      localStorage.setItem("kclink_tx_preset", audioTxEqPreset);
      localStorage.setItem("kclink_tx_bass", audioTxBass.toString());
      localStorage.setItem("kclink_tx_mid", audioTxMid.toString());
      localStorage.setItem("kclink_tx_treble", audioTxTreble.toString());
      localStorage.setItem("kclink_tx_limiter", audioTxLimiter ? "true" : "false");
    }

    function sendAudioToneConfig() {
      // โทนเสียง 3-Band EQ เป็นค่าเฉพาะเครื่อง/เฉพาะ User: ประมวลผลและบันทึกในเครื่องนี้เท่านั้น
      if (typeof saveAudioToneSettings === "function") saveAudioToneSettings();
      if (window.NativeBridge && typeof window.NativeBridge.setAudioToneEq === "function") {
        try {
          window.NativeBridge.setAudioToneEq(
            parseInt(audioRxBass, 10) || 0,
            parseInt(audioRxMid, 10) || 0,
            parseInt(audioRxTreble, 10) || 0,
            parseInt(audioTxBass, 10) || 0,
            parseInt(audioTxMid, 10) || 0,
            parseInt(audioTxTreble, 10) || 0,
            !!audioTxLimiter
          );
        } catch(e) {}
      }
    }



    if (window.NativeBridge) {

      try {

        if (window.NativeBridge.updateConfiguredPttKey) {

          window.NativeBridge.updateConfiguredPttKey(pttKeyCode);

        }

        if (window.NativeBridge.setHardwarePttEnabled) {

          window.NativeBridge.setHardwarePttEnabled(useHardwarePtt);

        }

        if (window.NativeBridge.updatePttToggleMode) {

          window.NativeBridge.updatePttToggleMode(isPttToggleMode);

        }

        applyAudioGains();
        if (typeof sendAudioToneConfig === "function") sendAudioToneConfig();

      } catch(e) {

        console.warn("Initial NativeBridge init error:", e);

      }

    }



    isCapturingKey = false;



    function updateWifiStatusUI(data) {

      const ssidEl = document.getElementById("wifi-val-ssid");

      const ipEl = document.getElementById("wifi-val-ip");

      const qualityEl = document.getElementById("wifi-val-quality");

      const badgeEl = document.getElementById("wifi-header-status-badge");

      const bar1 = document.getElementById("wifi-bar-1");

      const bar2 = document.getElementById("wifi-bar-2");

      const bar3 = document.getElementById("wifi-bar-3");



      if (!data) return;



      const connected = data.connected !== undefined ? data.connected : (data.wifi_connected !== undefined ? data.wifi_connected : true);

      const ssid = data.ssid || data.wifi_ssid || "IT-HOME6_2G";

      const ip = data.current_ip || data.ip || "192.168.1.245";

      const rssi = (data.rssi !== undefined) ? parseInt(data.rssi, 10) : ((data.wifi_rssi !== undefined) ? parseInt(data.wifi_rssi, 10) : -55);



      if (ssidEl) ssidEl.innerText = ssid;

      if (ipEl) ipEl.innerText = ip;



      if (!connected || rssi <= -95) {

        if (badgeEl) {

          badgeEl.innerText = "ไม่ได้เชื่อมต่อ";

          badgeEl.style.background = "rgba(239, 68, 68, 0.2)";

          badgeEl.style.borderColor = "#ef4444";

          badgeEl.style.color = "#f87171";

        }

        if (qualityEl) {

          qualityEl.style.color = "#94a3b8";

          qualityEl.innerText = "(ไม่ได้เชื่อมต่อ)";

        }

        if (bar1) bar1.style.background = "transparent";

        if (bar2) bar2.style.background = "transparent";

        if (bar3) bar3.style.background = "transparent";

        return;

      }



      if (badgeEl) {

        badgeEl.innerText = "เชื่อมต่อแล้ว";

        badgeEl.style.background = "rgba(34, 197, 94, 0.2)";

        badgeEl.style.borderColor = "#22c55e";

        badgeEl.style.color = "#4ade80";

      }



      // แสดงผลระดับความแรงของสัญญาณ Wi-Fi เป็น 3 สถานะตามแบบ:

      // 1. สัญญาณอ่อน: แถบสีแดง 1 ช่อง -> (สัญญาณอ่อน)

      // 2. สัญญาณปานกลาง: แถบสีแดง + แถบสีเหลือง -> (สัญญาณปานกลาง)

      // 3. สัญญาณดีมาก: แถบสีแดง + แถบสีเหลือง + แถบสีเขียว -> (สัญญาณดีมาก)

      if (rssi > -65) {

        if (bar1) bar1.style.background = "#f9071f";

        if (bar2) bar2.style.background = "#f9e707";

        if (bar3) bar3.style.background = "#2ff80a";

        if (qualityEl) {

          qualityEl.style.color = "#ee972d";

          qualityEl.innerText = "(สัญญาณดีมาก)";

        }

      } else if (rssi >= -80) {

        if (bar1) bar1.style.background = "#f9071f";

        if (bar2) bar2.style.background = "#f9e707";

        if (bar3) bar3.style.background = "transparent";

        if (qualityEl) {

          qualityEl.style.color = "#ee972d";

          qualityEl.innerText = "(สัญญาณปานกลาง)";

        }

      } else {

        if (bar1) bar1.style.background = "#f9071f";

        if (bar2) bar2.style.background = "transparent";

        if (bar3) bar3.style.background = "transparent";

        if (qualityEl) {

          qualityEl.style.color = "#ee972d";

          qualityEl.innerText = "(สัญญาณอ่อน)";

        }

      }

    }



    let isFetchingWifiStatus = false;

    let wifiStatusPollTimer = null;



    function startWifiStatusPolling() {

      stopWifiStatusPolling();

      loadWifiStatusFromStation();

      wifiStatusPollTimer = setInterval(() => {

        const modal = document.getElementById("settings-modal");

        const wifiGroup = document.querySelector(".settings-blue-group #wifi-val-ssid")?.closest(".settings-blue-group");

        if (!modal || !modal.classList.contains("open") || !wifiGroup || !wifiGroup.classList.contains("open")) {

          stopWifiStatusPolling();

          return;

        }

        loadWifiStatusFromStation();

      }, 2000);

    }



    function stopWifiStatusPolling() {

      if (wifiStatusPollTimer) {

        clearInterval(wifiStatusPollTimer);

        wifiStatusPollTimer = null;

      }

      isFetchingWifiStatus = false;

    }



    function loadWifiStatusFromStation(customBaseUrl = null) {

      if (isFetchingWifiStatus && !customBaseUrl) return;

      isFetchingWifiStatus = true;

      try {

        const baseUrl = customBaseUrl || getStationHttpBaseUrl();

        fetch(`${baseUrl}/api/network?t=${Date.now()}`, { mode: "cors" })

          .then(r => r.json())

          .then(data => {

            updateWifiStatusUI(data);

          })

          .catch(() => {

            fetch(`${baseUrl}/api/status?t=${Date.now()}`, { mode: "cors" })

              .then(r => r.json())

              .then(data => {

                updateWifiStatusUI(data);

              })

              .catch(() => {

                updateWifiStatusUI({

                  ssid: localStorage.getItem("kclink_last_ssid") || "IT-HOME6_2G",

                  current_ip: localStorage.getItem("kclink_ddns_host") || "192.168.1.245",

                  connected: true,

                  rssi: -55

                });

              });

          })

          .finally(() => {

            isFetchingWifiStatus = false;

          });

      } catch(e) {

        isFetchingWifiStatus = false;

      }

    }



    let diagHeartbeatTimer = null;
    function setAudioDiagActive(active) {
      if (diagHeartbeatTimer) {
        clearInterval(diagHeartbeatTimer);
        diagHeartbeatTimer = null;
      }
      const sendReq = (act) => {
        const msg = JSON.stringify({ type: "DIAG_REQ", active: !!act });
        if (ws && ws.readyState === WebSocket.OPEN) {
          try { ws.send(msg); } catch(e){}
        }
        if (window.NativeBridge && typeof window.NativeBridge.sendWsCommand === "function") {
          try { window.NativeBridge.sendWsCommand(msg); } catch(e){}
        }
      };
      sendReq(active);
      if (active) {
        // Heartbeat every 2.5s while active to ensure ESP32 continuous streaming
        diagHeartbeatTimer = setInterval(() => {
          const card = document.getElementById("audio-diag-card");
          const group = card ? card.closest(".settings-blue-group") : null;
          const modal = document.getElementById("settings-modal");
          const isVisible = modal && modal.classList.contains("open") && group && group.classList.contains("open");
          if (isVisible) {
            sendReq(true);
          } else {
            setAudioDiagActive(false);
          }
        }, 2500);
      }
    }



    function toggleSettingsGroup(headerElem) {

      const group = headerElem.closest(".settings-blue-group");

      if (!group) return;

      const wasOpen = group.classList.contains("open");



      // Accordion: ปิด Tab อื่นทั้งหมดเพื่อให้แสดงเฉพาะ Tab ที่เลือก

      document.querySelectorAll(".settings-blue-group").forEach(g => {

        if (g !== group) g.classList.remove("open");

      });



      if (wasOpen) {

        group.classList.remove("open");

        stopWifiStatusPolling();

        if (typeof isSettingsCamStreaming !== "undefined" && isSettingsCamStreaming) {

          if (typeof stopSettingsCamStream === "function") stopSettingsCamStream();

        }

        if (group.querySelector("#audio-diag-card")) {
          setAudioDiagActive(false);
        }
        if (typeof setMemoryChRealtimeActive === "function") {
          setMemoryChRealtimeActive(false);
        }

      } else {

        group.classList.add("open");

        if (group.querySelector("#wifi-val-ssid")) {

          startWifiStatusPolling();

        } else {

          stopWifiStatusPolling();

        }

        if (group.querySelector("#ddns-host") && typeof loadDdnsFromStation === "function") {

          loadDdnsFromStation(false);

        }

        if (group.querySelector("#memory-channels-container")) {
          if (typeof syncMemoryChannelsFromStation === "function") {
            syncMemoryChannelsFromStation(true);
          } else if (typeof renderMemoryChannelsUI === "function") {
            renderMemoryChannelsUI();
          }
          if (typeof setMemoryChRealtimeActive === "function") {
            setMemoryChRealtimeActive(true);
          }
        }

        if (group.querySelector("#audio-diag-card")) {

          setAudioDiagActive(true);

        }

        setTimeout(() => {

          headerElem.scrollIntoView({ behavior: "smooth", block: "nearest" });

        }, 100);

      }

    }



    function openSettingsModal(focusUserField = false) {
      // Check if Release Delay group is open; if so, activate diag
      const diagGrp = document.querySelector(".settings-blue-group.open #audio-diag-card");
      if (diagGrp) {
        setAudioDiagActive(true);
      } else {
        setAudioDiagActive(false);
      }
      const memGrp = document.querySelector(".settings-blue-group.open #memory-channels-container");
      if (memGrp) {
        if (typeof setMemoryChRealtimeActive === "function") setMemoryChRealtimeActive(true);
      } else {
        if (typeof setMemoryChRealtimeActive === "function") setMemoryChRealtimeActive(false);
      }

      try {
        memoryChannelsDirty = false;
        voxConfigDirty = false;

        if (typeof loadProfilesFromStorage === "function") loadProfilesFromStorage();

        if (typeof populateProfileSelectUI === "function") populateProfileSelectUI();

        if (typeof initAppVersionUI === "function") initAppVersionUI();

        if (typeof loadWifiStatusFromStation === "function") loadWifiStatusFromStation();

        if (typeof loadDdnsFromStation === "function") loadDdnsFromStation();

        if (typeof syncMemoryChannelsFromStation === "function") {
          syncMemoryChannelsFromStation(true);
        } else if (typeof renderMemoryChannelsUI === "function") {
          renderMemoryChannelsUI();
        }



        // ปิดทุก Tab เป็นค่าเริ่มต้นเมื่อเปิดหน้าตั้งค่า

        document.querySelectorAll(".settings-blue-group").forEach(g => g.classList.remove("open"));



        // Load User field

        const userField = document.getElementById("input-settings-callsign");

        if (userField) {

          userField.value = localStorage.getItem("kclink_callsign") || myCallsign || "ANDROID";

        }



        // Load Connection Mode

        const modeSel = document.getElementById("sel-connection-mode");

        connectionMode = localStorage.getItem("kclink_conn_mode") || "MANUAL";

        if (modeSel) {

          modeSel.value = connectionMode;

        }

        if (typeof onConnectionModeChange === "function") onConnectionModeChange(connectionMode);



        const selTheme = document.getElementById("sel-theme");

        if (selTheme) selTheme.value = currentTheme;

        const selStart = document.getElementById("sel-start-tone");

        if (selStart) selStart.value = pttStartTone;

        const selEnd = document.getElementById("sel-end-tone");

        if (selEnd) selEnd.value = pttEndTone;

        const chkHw = document.getElementById("chk-hw-ptt");

        if (chkHw) chkHw.checked = useHardwarePtt;



        const resBox = document.getElementById("ddns-test-result");

        if (resBox) resBox.style.display = "none";



        if (typeof onStartToneChange === "function") onStartToneChange();

        if (typeof onEndToneChange === "function") onEndToneChange();

        if (typeof updatePttKeyUI === "function") updatePttKeyUI();



        // Audio Gain Boost Settings

        const selMicGain = document.getElementById("sel-mic-gain");

        if (selMicGain) selMicGain.value = audioMicGain.toFixed(1);

        const selSpkGain = document.getElementById("sel-speaker-gain");

        if (selSpkGain) selSpkGain.value = (Math.abs(audioSpeakerGain - 1.25) < 0.05) ? "1.25" : audioSpeakerGain.toFixed(1);

        const chkAgc = document.getElementById("chk-audio-agc");

        if (chkAgc) chkAgc.checked = audioAgcEnabled;
        const chkTxNf = document.getElementById("chk-tx-noise-filter");
        if (chkTxNf) chkTxNf.checked = txNoiseFilterEnabled;



        const savedVoxThresh = localStorage.getItem("kclink_vox_threshold") || "200";

        const savedVoxHang = localStorage.getItem("kclink_vox_hang") || "200";

        const selVox = document.getElementById("sel-vox-sens");

        if (selVox) {

          selVox.value = savedVoxThresh;

          const badge = document.getElementById("vox-sens-badge");

          if (badge && selVox.selectedIndex >= 0) badge.innerText = selVox.options[selVox.selectedIndex].text.split(" - ")[0];

        }

        const selHang = document.getElementById("sel-vox-hang");

        if (selHang) {

          selHang.value = savedVoxHang;

          const badgeHang = document.getElementById("vox-hang-badge");

          if (badgeHang && selHang.selectedIndex >= 0) badgeHang.innerText = selHang.options[selHang.selectedIndex].text.split(" - ")[0];

        }

        if (typeof updateAudioGainBadges === "function") updateAudioGainBadges();

        if (typeof syncAudioToneUI === "function") syncAudioToneUI();



        if (typeof syncSettingsCamRoiSliders === "function") syncSettingsCamRoiSliders();

        if (typeof syncRealCamRoiFromStation === "function") syncRealCamRoiFromStation();

      } catch (err) {

        console.error("openSettingsModal initialization warning:", err);

      }



      const modal = document.getElementById("settings-modal");

      if (modal) modal.classList.add("open");

      const mc = document.querySelector("#settings-modal .modal-content");

      if (mc) mc.scrollTop = 0;



      if (focusUserField) {

        const userField = document.getElementById("input-settings-callsign");

        if (userField) {

          const userGroup = userField.closest(".settings-blue-group");

          if (userGroup) userGroup.classList.add("open");

          setTimeout(() => {

            userField.scrollIntoView({ behavior: 'smooth', block: 'center' });

            userField.focus();

            userField.select();

          }, 150);

        }

      }

    }

    function closeSettingsModal() {
      setAudioDiagActive(false);
      if (typeof setMemoryChRealtimeActive === "function") setMemoryChRealtimeActive(false);

      cancelKeyCapture();

      stopWifiStatusPolling();

      if (typeof stopSettingsCamStream === "function") {

        stopSettingsCamStream();

      }

      document.getElementById("settings-modal").classList.remove("open");

    }



    function onStartToneChange() {

      const val = document.getElementById("sel-start-tone").value;

      const box = document.getElementById("start-upload-box");

      box.style.display = (val === "custom") ? "flex" : "none";

      if (customStartAudio) {

        document.getElementById("start-file-name").innerText = "✓ มีไฟล์เสียงในระบบแล้ว";

        document.getElementById("start-file-name").style.color = "#34d399";

      } else {

        document.getElementById("start-file-name").innerText = "ยังไม่ได้เลือกไฟล์";

        document.getElementById("start-file-name").style.color = "#94a3b8";

      }

    }



    function onEndToneChange() {

      const val = document.getElementById("sel-end-tone").value;

      const box = document.getElementById("end-upload-box");

      box.style.display = (val === "custom") ? "flex" : "none";

      if (customEndAudio) {

        document.getElementById("end-file-name").innerText = "✓ มีไฟล์เสียงในระบบแล้ว";

        document.getElementById("end-file-name").style.color = "#34d399";

      } else {

        document.getElementById("end-file-name").innerText = "ยังไม่ได้เลือกไฟล์";

        document.getElementById("end-file-name").style.color = "#94a3b8";

      }

    }



    function handleAudioUpload(type, inputElem) {

      if (!inputElem.files || !inputElem.files[0]) return;

      const file = inputElem.files[0];

      const reader = new FileReader();

      reader.onload = function(e) {

        const base64Data = e.target.result;

        if (type === 'start') {

          customStartAudio = base64Data;

          localStorage.setItem("kclink_custom_start", base64Data);

          document.getElementById("start-file-name").innerText = `✓ ${file.name}`;

          document.getElementById("start-file-name").style.color = "#34d399";

        } else {

          customEndAudio = base64Data;

          localStorage.setItem("kclink_custom_end", base64Data);

          document.getElementById("end-file-name").innerText = `✓ ${file.name}`;

          document.getElementById("end-file-name").style.color = "#34d399";

        }

      };

      reader.readAsDataURL(file);

    }



    // Hardware Key Helpers

    function getFriendlyKeyLabel(code, key) {

      if (code === "AudioVolumeDown" || key === "VolumeDown") return "ปุ่มลดเสียง (Volume Down)";

      if (code === "AudioVolumeUp" || key === "VolumeUp") return "ปุ่มเพิ่มเสียง (Volume Up)";

      if (code === "MediaPlayPause" || key === "MediaPlayPause") return "ปุ่มรีโมทหูฟัง (Play/Pause)";

      if (code === "ArrowDown" || key === "ArrowDown") return "ปุ่มลูกศรลง (Arrow Down)";

      if (code === "ArrowUp" || key === "ArrowUp") return "ปุ่มลูกศรขึ้น (Arrow Up)";

      if (code === "Space" || key === " ") return "ปุ่ม Spacebar";

      if (code && code.startsWith("Key")) return `ปุ่มตัวอักษร ${code.substring(3)}`;

      return `${code || key}`;

    }



    // ------------------------------------------------------------------------

    // REAL-TIME AUDIO DIAGNOSTIC MONITOR

    // ------------------------------------------------------------------------

    let diagHistory = new Array(70).fill(0);

    let diagMaxScale = 2500;



    function updateAudioDiagUI(rms, peak, thresh, isVox) {

      const valRms = document.getElementById("diag-val-rms");

      const valPeak = document.getElementById("diag-val-peak");

      const valThresh = document.getElementById("diag-val-thresh");

      const meterBar = document.getElementById("diag-meter-bar");

      const threshMarker = document.getElementById("diag-thresh-line");

      const dot = document.getElementById("diag-vox-dot");

      const badge = document.getElementById("diag-vox-status");

      const canvas = document.getElementById("diag-waveform-canvas");



      if (valRms) valRms.innerText = rms;

      if (valPeak) valPeak.innerText = peak;

      if (valThresh) valThresh.innerText = thresh;



      // Dynamic scale

      if (thresh * 2 > diagMaxScale) diagMaxScale = thresh * 2;

      if (rms * 1.3 > diagMaxScale) diagMaxScale = Math.round(rms * 1.3);

      if (peak * 1.1 > diagMaxScale) diagMaxScale = Math.round(peak * 1.1);



      // Meter Bar

      if (meterBar) {

        let pct = Math.min(100, Math.max(0, (rms / diagMaxScale) * 100));

        meterBar.style.width = pct + "%";

      }

      // Threshold Marker

      if (threshMarker) {

        let threshPct = Math.min(100, Math.max(0, (thresh / diagMaxScale) * 100));

        threshMarker.style.left = threshPct + "%";

      }



            // Status Badge: (STANDBY) สีเทา เมื่อ Peak < thresh, (BUSY) สีเขียว เมื่อ Peak >= thresh

      if (badge && dot) {

        const isBusy = (peak >= thresh);

        if (isBusy) {

          badge.className = "diag-vox-badge active";

          badge.innerText = "(BUSY)";

          dot.className = "diag-dot active";

        } else {

          badge.className = "diag-vox-badge standby";

          badge.innerText = "(STANDBY)";

          dot.className = "diag-dot";

        }

      }



      // Waveform History

      diagHistory.push(rms);

      if (diagHistory.length > 70) diagHistory.shift();



      if (canvas && canvas.getContext) {

        if (canvas.offsetWidth > 50 && canvas.width !== canvas.offsetWidth) {

          canvas.width = canvas.offsetWidth;

        }

        const ctx = canvas.getContext("2d");

        const w = canvas.width || 340;

        const h = canvas.height || 48;

        ctx.clearRect(0, 0, w, h);



        // Center guideline

        ctx.strokeStyle = "rgba(30, 41, 59, 0.6)";

        ctx.lineWidth = 1;

        ctx.beginPath();

        ctx.moveTo(0, h / 2);

        ctx.lineTo(w, h / 2);

        ctx.stroke();



        // Threshold Reference Line

        const threshY = Math.max(2, Math.min(h - 2, h - (thresh / diagMaxScale) * h));

        ctx.strokeStyle = "rgba(251, 191, 36, 0.75)";

        ctx.lineWidth = 1;

        ctx.setLineDash([4, 3]);

        ctx.beginPath();

        ctx.moveTo(0, threshY);

        ctx.lineTo(w, threshY);

        ctx.stroke();

        ctx.setLineDash([]);



        // Label for Threshold

        ctx.fillStyle = "#fbbf24";

        ctx.font = "9px monospace";

        ctx.fillText("VOX: " + thresh, 4, Math.max(10, threshY - 2));



        // Wave curve

        ctx.beginPath();

        const step = w / (diagHistory.length - 1);

        for (let i = 0; i < diagHistory.length; i++) {

          const val = diagHistory[i];

          const y = Math.max(2, Math.min(h - 2, h - (val / diagMaxScale) * h));

          if (i === 0) ctx.moveTo(0, y);

          else ctx.lineTo(i * step, y);

        }

        ctx.strokeStyle = (peak >= thresh || isVox) ? "#22c55e" : "#06b6d4";

        ctx.lineWidth = 1.8;

        ctx.stroke();



        // Filled area

        ctx.lineTo(w, h);

        ctx.lineTo(0, h);

        ctx.closePath();

        const fillGrad = ctx.createLinearGradient(0, 0, 0, h);

        if (isVox) {

          fillGrad.addColorStop(0, "rgba(34, 197, 94, 0.35)");

          fillGrad.addColorStop(1, "rgba(34, 197, 94, 0.0)");

        } else {

          fillGrad.addColorStop(0, "rgba(6, 182, 212, 0.25)");

          fillGrad.addColorStop(1, "rgba(6, 182, 212, 0.0)");

        }

        ctx.fillStyle = fillGrad;

        ctx.fill();

      }

    }



    // ------------------------------------------------------------------------

    // PTT LOCK MODE

    // ------------------------------------------------------------------------

    function togglePttLock() {

      if (isTxActive) {

        stopTx();

      }

      isPttLocked = !isPttLocked;

      localStorage.setItem("kclink_ptt_locked", isPttLocked ? "true" : "false");

      updatePttLockUI();
    updateSpeakerMuteUI();

      if (isPttLocked) {

        showToast("🔒 ล็อคคีย์ PTT แล้ว (ป้องกันการกดส่ง)", 2000);

      } else {

        showToast("🔓 ปลดล็อคคีย์ PTT แล้ว", 2000);

      }

    }



    let isSpeakerMuted = false;
    try {
      isSpeakerMuted = localStorage.getItem("kclink_speaker_muted") === "true";
    } catch (e) {}

    function updateSpeakerMuteUI() {
      const btn = document.getElementById("btn-speaker-mute");
      if (btn) {
        if (isSpeakerMuted) {
          btn.className = "btn-speaker-mute muted";
          btn.title = "ปิดเสียงลำโพงอยู่ (แตะเพื่อเปิดเสียง)";
          btn.innerHTML = `<svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round"><polygon points="11 5 6 9 2 9 2 15 6 15 11 19 11 5"></polygon><line x1="23" y1="9" x2="17" y2="15"></line><line x1="17" y1="9" x2="23" y2="15"></line></svg>`;
        } else {
          btn.className = "btn-speaker-mute unmuted";
          btn.title = "เปิดเสียงลำโพงอยู่ (แตะเพื่อปิดเสียง)";
          btn.innerHTML = `<svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round"><polygon points="11 5 6 9 2 9 2 15 6 15 11 19 11 5"></polygon><path d="M15.54 8.46a5 5 0 0 1 0 7.07"></path><path d="M19.07 4.93a10 10 0 0 1 0 14.14"></path></svg>`;
        }
      }
      if (window.NativeBridge && typeof window.NativeBridge.setSpeakerMuted === "function") {
        try {
          window.NativeBridge.setSpeakerMuted(isSpeakerMuted);
        } catch(e) {}
      }
    }

    function toggleSpeakerMute() {
      isSpeakerMuted = !isSpeakerMuted;
      try {
        localStorage.setItem("kclink_speaker_muted", isSpeakerMuted ? "true" : "false");
      } catch (e) {}
      updateSpeakerMuteUI();
      if (window.NativeBridge && typeof window.NativeBridge.setSpeakerMuted === "function") {
        try {
          window.NativeBridge.setSpeakerMuted(isSpeakerMuted);
        } catch(e) {}
      }
      if (typeof applyAudioGains === "function") {
        applyAudioGains();
        if (typeof sendAudioToneConfig === "function") sendAudioToneConfig();
      }
      if (typeof showToast === "function") {
        if (isSpeakerMuted) {
          showToast("🔇 ปิดเสียงลำโพงชั่วคราว (S-meter ยังทำงานปกติ)", 2500);
        } else {
          showToast("🔊 เปิดเสียงลำโพงแล้ว", 2500);
        }
      }
    }

    let activeRemoteTxUser = "";

    function updatePttLockUI() {

      const btn = document.getElementById("btn-ptt-lock");

      const pttBtn = document.getElementById("btn-ptt");

      if (btn) {

        if (isPttLocked) {

          btn.className = "btn-ptt-lock locked";

          btn.title = "คีย์ PTT ถูกล็อค (แตะเพื่อเปิดไมค์)";

          btn.innerHTML = `<svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round"><line x1="2" y1="2" x2="22" y2="22"></line><path d="M18.89 13.23A7.12 7.12 0 0 0 19 12v-2"></path><path d="M5 10v2a7 7 0 0 0 12 5"></path><path d="M15 9.34V5a3 3 0 0 0-5.68-1.33"></path><path d="M9 9v3a3 3 0 0 0 5.12 2.12"></path><line x1="12" y1="19" x2="12" y2="22"></line><line x1="8" y1="22" x2="16" y2="22"></line></svg>`;

        } else {

          btn.className = "btn-ptt-lock unlocked";

          btn.title = "ล็อค / ปลดล็อคคีย์ PTT (ไมค์พร้อมส่ง)";

          btn.innerHTML = `<svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round"><path d="M12 2a3 3 0 0 0-3 3v7a3 3 0 0 0 6 0V5a3 3 0 0 0-3-3z"></path><path d="M19 10v2a7 7 0 0 1-14 0v-2"></path><line x1="12" y1="19" x2="12" y2="22"></line><line x1="8" y1="22" x2="16" y2="22"></line></svg>`;

        }

      }

      if (pttBtn) {

        if (isPttLocked) {

          pttBtn.classList.add("ptt-locked");

        } else {

          pttBtn.classList.remove("ptt-locked");

        }

      }

    }



    // ------------------------------------------------------------------------

    // PTT TOGGLE MODE (SECTION 4.2 TOGGLE BUTTON)

    // ------------------------------------------------------------------------

    isPttToggleMode = localStorage.getItem("kclink_ptt_toggle_mode") === "true";



    function togglePttMode() {

      setPttToggleMode(!isPttToggleMode);

    }



    function setPttToggleMode(enabled) {

      isPttToggleMode = !!enabled;

      localStorage.setItem("kclink_ptt_toggle_mode", isPttToggleMode ? "true" : "false");

      if (window.NativeBridge && typeof window.NativeBridge.updatePttToggleMode === "function") {

        try { window.NativeBridge.updatePttToggleMode(isPttToggleMode); } catch(e) {}

      }

      if (!isPttToggleMode && isTxActive) {

        stopTx();

      }

      updatePttToggleModeUI();

    updatePttLockUI();

    }



    function updatePttToggleModeUI() {

      const btn = document.getElementById("btn-ptt-toggle-mode");

      const lbl = document.getElementById("ptt-toggle-mode-label");



      if (isPttToggleMode) {

        if (btn) btn.className = "btn-ptt-toggle-mode toggle-on";

        if (lbl) lbl.innerText = "TOGGLE ON";

      } else {

        if (btn) btn.className = "btn-ptt-toggle-mode toggle-off";

        if (lbl) lbl.innerText = "TOGGLE OFF";

      }

      updatePttKeyUI();

    }



    function updatePttKeyUI() {

      const keyLabelElem = document.getElementById("current-key-label");

      const keyBadgeElem = document.getElementById("current-key-badge");

      if (keyLabelElem) keyLabelElem.innerText = pttKeyLabel;

      if (keyBadgeElem) keyBadgeElem.innerText = pttKeyCode || pttKeyName;



      const hint = document.getElementById("ptt-sub-text");

      const mainLbl = document.getElementById("ptt-main-label");



      if (mainLbl) {

        if (isTxActive) {

          mainLbl.innerText = isPttToggleMode ? "TX ON AIR (กดเพื่อหยุด)" : "TX ON AIR (กำลังส่ง)";

        } else {

          mainLbl.innerText = "PTT";

        }

      }



      if (hint) {

        if (!isLoggedIn) {

          hint.innerText = "แตะที่นี่เพื่อเข้าสู่ระบบด้วยนามเรียกขาน";

        } else if (isPttToggleMode) {

          hint.innerText = isTxActive ? "กำลังส่งเสียง (กด PTT อีกครั้งเพื่อหยุด)" : "กด 1 ครั้งเพื่อพูด กดอีกครั้งเพื่อหยุด";

        } else if (!useHardwarePtt) {

          hint.innerText = "กดค้างเพื่อส่งเสียง (ปิดใช้งานปุ่มนอกจอ)";

        } else {

          hint.innerText = `กดค้างเพื่อพูด หรือใช้ ${pttKeyLabel.split(' ')[0]}`;

        }

      }

    }



    function toggleKeyCapture() {

      if (isCapturingKey) {

        cancelKeyCapture();

      } else {

        startKeyCapture();

      }

    }



    function startKeyCapture() {

      isCapturingKey = true;

      const btn = document.getElementById("btn-capture-key");

      if (btn) btn.classList.add("capturing");

      const icon = document.getElementById("capture-btn-icon");

      if (icon) icon.innerText = "🔴";

      const txt = document.getElementById("capture-btn-text");

      if (txt) txt.innerText = "กำลังรอรับการกดปุ่ม... (กด ESC เพื่อยกเลิก)";

      const hint = document.getElementById("capture-hint-box");

      if (hint) hint.style.display = "block";



      if (window.NativeBridge && window.NativeBridge.setKeyCaptureMode) {

        try { window.NativeBridge.setKeyCaptureMode(true); } catch(e) {}

      }

    }



    function cancelKeyCapture() {

      isCapturingKey = false;

      const btn = document.getElementById("btn-capture-key");

      if (btn) btn.classList.remove("capturing");

      const icon = document.getElementById("capture-btn-icon");

      if (icon) icon.innerText = "⌨️";

      const txt = document.getElementById("capture-btn-text");

      if (txt) txt.innerText = "กดเพื่อตรวจจับปุ่มใหม่ (Learn Key)";

      const hint = document.getElementById("capture-hint-box");

      if (hint) hint.style.display = "none";



      if (window.NativeBridge && window.NativeBridge.setKeyCaptureMode) {

        try { window.NativeBridge.setKeyCaptureMode(false); } catch(e) {}

      }

    }



    function saveLearnedKey(code, key, customLabel) {

      pttKeyCode = code || key;

      pttKeyName = key || code;

      pttKeyLabel = customLabel || getFriendlyKeyLabel(code, key);



      localStorage.setItem("kclink_ptt_code", pttKeyCode);

      localStorage.setItem("kclink_ptt_key", pttKeyName);

      localStorage.setItem("kclink_ptt_label", pttKeyLabel);



      if (window.NativeBridge && window.NativeBridge.updateConfiguredPttKey) {

        try { window.NativeBridge.updateConfiguredPttKey(pttKeyCode); } catch(e) {}

      }

      if (window.NativeBridge && window.NativeBridge.setKeyCaptureMode) {

        try { window.NativeBridge.setKeyCaptureMode(false); } catch(e) {}

      }



      cancelKeyCapture();

      updatePttKeyUI();



      try {

        const ctx = getAudioContext();

        const now = ctx.currentTime;

        const osc = ctx.createOscillator();

        const g = ctx.createGain();

        osc.connect(g); g.connect(ctx.destination);

        osc.frequency.setValueAtTime(800, now);

        osc.frequency.setValueAtTime(1200, now + 0.08);

        g.gain.setValueAtTime(0.1, now);

        g.gain.exponentialRampToValueAtTime(0.001, now + 0.16);

        osc.start(now); osc.stop(now + 0.17);

      } catch (e) {}



      showToast(`✓ บันทึกปุ่ม PTT สำเร็จ: ${pttKeyLabel}`, 2500);

    }



    function resetPttKeyToDefault() {

      pttKeyCode = "AudioVolumeDown";

      pttKeyName = "VolumeDown";

      pttKeyLabel = "ปุ่มลดเสียง (Volume Down)";



      localStorage.setItem("kclink_ptt_code", pttKeyCode);

      localStorage.setItem("kclink_ptt_key", pttKeyName);

      localStorage.setItem("kclink_ptt_label", pttKeyLabel);



      if (window.NativeBridge && window.NativeBridge.updateConfiguredPttKey) {

        try { window.NativeBridge.updateConfiguredPttKey(pttKeyCode); } catch(e) {}

      }

      if (window.NativeBridge && window.NativeBridge.setKeyCaptureMode) {

        try { window.NativeBridge.setKeyCaptureMode(false); } catch(e) {}

      }



      cancelKeyCapture();

      updatePttKeyUI();

      showToast("✓ คืนค่าปุ่ม PTT เป็นปุ่มลดเสียงแล้ว", 2500);

    }



    async function saveSettings() {

      let activeProf = null;

      try {

        saveCurrentInputsToActiveProfile();

        localStorage.setItem("kclink_profiles", JSON.stringify(connectionProfiles));

        localStorage.setItem("kclink_active_profile_id", activeProfileId);



        activeProf = getActiveProfile();

        if (activeProf) {

          localStorage.setItem("kclink_ddns_host", activeProf.host || "");

          localStorage.setItem("kclink_ddns_port", activeProf.port || "80");

        }



        const userInput = document.getElementById("input-settings-callsign");

        if (userInput) {

          myCallsign = userInput.value.trim().toUpperCase() || "ANDROID";

          localStorage.setItem("kclink_callsign", myCallsign);

          sessionStorage.setItem("kclink_callsign", myCallsign);

        }



        const modeSel = document.getElementById("sel-connection-mode");

        if (modeSel) {

          connectionMode = modeSel.value;

          localStorage.setItem("kclink_conn_mode", connectionMode);

        }



        const selStart = document.getElementById("sel-start-tone");

        if (selStart) pttStartTone = selStart.value;

        const selEnd = document.getElementById("sel-end-tone");

        if (selEnd) pttEndTone = selEnd.value;

        const chkHw = document.getElementById("chk-hw-ptt");

        if (chkHw) useHardwarePtt = chkHw.checked;



        localStorage.setItem("kclink_start_tone", pttStartTone);

        localStorage.setItem("kclink_end_tone", pttEndTone);

        localStorage.setItem("kclink_use_hw_ptt", useHardwarePtt);

        localStorage.setItem("kclink_theme", currentTheme);



        // Save Audio Gain Settings

        const selMicGain = document.getElementById("sel-mic-gain");

        if (selMicGain) audioMicGain = parseFloat(selMicGain.value) || 2.0;

        const selSpkGain = document.getElementById("sel-speaker-gain");

        if (selSpkGain) audioSpeakerGain = parseFloat(selSpkGain.value) || 1.5;

        const chkAgc = document.getElementById("chk-audio-agc");

        if (chkAgc) audioAgcEnabled = chkAgc.checked;



        localStorage.setItem("kclink_mic_gain", audioMicGain.toString());

        localStorage.setItem("kclink_speaker_gain", audioSpeakerGain.toString());

        localStorage.setItem("kclink_audio_agc", audioAgcEnabled ? "true" : "false");
        const chkTxNf = document.getElementById("chk-tx-noise-filter");
        if (chkTxNf) txNoiseFilterEnabled = chkTxNf.checked;
        localStorage.setItem("kclink_tx_noise_filter", txNoiseFilterEnabled ? "true" : "false");

        applyAudioGains();
        if (typeof sendAudioToneConfig === "function") sendAudioToneConfig();

        if (typeof saveAudioToneSettings === "function") saveAudioToneSettings();
        if (typeof sendAudioToneConfig === "function") sendAudioToneConfig();



        applyTheme(currentTheme);
      updateFrequencyUI();

        updatePttKeyUI();

        updateActiveLinkBadgeUI();

        updateAuthUI();



        if (window.NativeBridge) {

          if (window.NativeBridge.updateConfiguredPttKey) {

            try { window.NativeBridge.updateConfiguredPttKey(pttKeyCode); } catch(e) {}

          }

          if (window.NativeBridge.setHardwarePttEnabled) {

            try { window.NativeBridge.setHardwarePttEnabled(useHardwarePtt); } catch(e) {}

          }

        }



        // บันทึกและส่งค่าเวลาปล่อยคีย์และความไว VOX ไปยัง ESP32 เฉพาะเมื่อมีการแก้ไขจริง

        if (typeof voxConfigDirty !== "undefined" && voxConfigDirty) {

          const selVox = document.getElementById("sel-vox-sens");

          const selHang = document.getElementById("sel-vox-hang");

          if (selVox && selHang) {

            const thresh = parseInt(selVox.value, 10) || 200;

            const hang = parseInt(selHang.value, 10) || 200;

            sendVoxConfig(thresh, hang);

          }

          voxConfigDirty = false;

        }



        if (typeof saveMemoryChannelsFromUI === "function" && typeof memoryChannelsDirty !== "undefined" && memoryChannelsDirty) {

          try { await saveMemoryChannelsFromUI(); } catch(e) {}

        }

      } catch(err) {

        console.error("saveSettings error:", err);

      } finally {

        closeSettingsModal();

      }



      if (!activeProf) activeProf = getActiveProfile();

      const idx = connectionProfiles.indexOf(activeProf) + 1;

      showToast("✓ บันทึกการตั้งค่าเรียบร้อยแล้ว (Server " + idx + ": " + (activeProf.name || activeProf.host) + ")", 3000);



      if (isLoggedIn) {

        updateAuthUI();

        connectGateway();

      }

    }



    async function testDdnsInSettings() {

      const hostInput = document.getElementById("input-ddns-host");

      const portInput = document.getElementById("input-ddns-port");

      const btnTest = document.getElementById("btn-test-ddns");

      const resultBox = document.getElementById("ddns-test-result");



      const host = hostInput ? hostInput.value.trim() : "";

      const port = portInput ? portInput.value.trim() || "80" : "80";



      if (!host) {

        resultBox.style.display = "block";

        resultBox.style.background = "rgba(245, 158, 11, 0.15)";

        resultBox.style.border = "1px solid #f59e0b";

        resultBox.style.color = "#fbbf24";

        resultBox.innerHTML = "⚠️ กรุณากรอกชื่อ DDNS Domain หรือ IP ปลายทางก่อนกดทดสอบ";

        return;

      }



      btnTest.disabled = true;

      btnTest.innerText = "⏳ กำลังทดสอบเชื่อมต่อ...";

      resultBox.style.display = "block";

      resultBox.style.background = "rgba(15, 23, 42, 0.6)";

      resultBox.style.border = "1px solid #334155";

      resultBox.style.color = "#94a3b8";

      resultBox.innerHTML = `กำลังทดสอบเชื่อมต่อไปยัง <b>${host}:${port}</b>...`;



      const check = await checkStationConnection(host, port);

      btnTest.disabled = false;

      btnTest.innerText = "⚡ ทดสอบการเชื่อมต่อ (Test Connection)";



      if (check.ok) {

        const cleanHost = host.replace(/^https?:\/\//i, '').replace(/^wss?:\/\//i, '').trim().split('/')[0];
        const scheme = (String(port) === "443" || String(port) === "8443") ? "https" : "http";
        const testBaseUrl = (String(port) === "80" || String(port) === "443") ? `${scheme}://${cleanHost}` : `${scheme}://${cleanHost}:${port}`;
        if (typeof syncAllCentralSettingsFromUrl === "function") {
          await syncAllCentralSettingsFromUrl(testBaseUrl);
        }

        resultBox.style.background = "rgba(16, 185, 129, 0.15)";

        resultBox.style.border = "1px solid #10b981";

        resultBox.style.color = "#34d399";

        resultBox.innerHTML = `✓ <b>เชื่อมต่อสำเร็จ!</b> ดึงค่าตั้งค่าส่วนกลางจาก <code>${host}:${port}</code> มาแสดงเรียบร้อยแล้ว สามารถกด "บันทึกการตั้งค่า" ได้เลย`;

      } else {

        resultBox.style.background = "rgba(239, 68, 68, 0.15)";

        resultBox.style.border = "1px solid #ef4444";

        resultBox.style.color = "#f87171";

        resultBox.innerHTML = `❌ <b>เชื่อมต่อไม่สำเร็จ:</b> ${check.error}<br><span style="font-size:10px; color:#cbd5e1;">คำแนะนำ: ตรวจสอบการสะกดชื่อ DDNS, พอร์ตที่ Forward ไว้บน Router หรือเปิดไฟกล่อง ESP32</span>`;

      }

    }



    function copyRemoteUrl() {

      const host = document.getElementById("input-ddns-host").value.trim();

      const port = document.getElementById("input-ddns-port").value.trim() || "80";

      if (!host) {

        alert("⚠️ กรุณาระบุชื่อ Dynamic DNS Domain ก่อน (เช่น mybox.duckdns.org หรือ ddns.net)");

        return;

      }

      const cleanHost = host.replace(/^https?:\/\//i, '');

      const url = `http://${cleanHost}:${port}/`;

      if (navigator.clipboard && navigator.clipboard.writeText) {

        navigator.clipboard.writeText(url).then(() => {

          showToast(`✓ คัดลอกลิงก์สำเร็จ: ${url}`, 4000);

        }).catch(() => {

          prompt("คัดลอกลิงก์สำหรับเปิดจากนอกบ้าน:", url);

        });

      } else {

        prompt("คัดลอกลิงก์สำหรับเปิดจากนอกบ้าน:", url);

      }

    }



    function testRemoteUrl() {

      const host = document.getElementById("input-ddns-host").value.trim();

      const port = document.getElementById("input-ddns-port").value.trim() || "80";

      if (!host) {

        alert("⚠️ กรุณาระบุชื่อ Dynamic DNS Domain ก่อน");

        return;

      }

      const cleanHost = host.replace(/^https?:\/\//i, '');

      window.open(`http://${cleanHost}:${port}/`, "_blank");

    }







    // ------------------------------------------------------------------------

    // WEB AUDIO ENGINE & LOW-LATENCY 16kHz G.711 u-law (2:1, 128 kbps) RELAY

    // ------------------------------------------------------------------------

    let nextRxPlayTime = 0;

    const MULAW_DECODE_TABLE = (() => {
      const tbl = new Int16Array(256);
      for (let i = 0; i < 256; i++) {
        const u = (~i) & 0xFF;
        let t = ((u & 0x0F) << 3) + 0x84;
        t <<= (u & 0x70) >> 4;
        tbl[i] = (u & 0x80) ? (0x84 - t) : (t - 0x84);
      }
      return tbl;
    })();

    function linearToMulaw(sample) {
      let s = sample;
      let sign = 0;
      if (s < 0) {
        sign = 0x80;
        s = -s;
      }
      if (s > 32635) s = 32635;
      s += 0x84;
      let exp = 7;
      for (let mask = 0x4000; (s & mask) === 0 && exp > 0; exp--, mask >>= 1) {}
      const mantissa = (s >> (exp + 3)) & 0x0F;
      return (~(sign | (exp << 4) | mantissa)) & 0xFF;
    }

    function isOpusPacket(u8) {
      return u8 && u8.length >= 3 && u8[0] === 0x4B && u8[1] === 0x4F;
    }

    let webOpusDecoder = null;
    let webOpusDecoderReady = false;
    let webOpusDecoderLoading = false;

    function ensureWebOpusDecoder() {
      if (webOpusDecoderReady) return true;
      if (webOpusDecoderLoading) return false;
      const ns = window["opus-decoder"];
      if (!ns || typeof ns.OpusDecoder !== "function") return false;
      webOpusDecoderLoading = true;
      try {
        webOpusDecoder = new ns.OpusDecoder({ sampleRate: 16000, channels: 1 });
        webOpusDecoder.ready.then(() => {
          webOpusDecoderReady = true;
          webOpusDecoderLoading = false;
        }).catch(() => {
          webOpusDecoderLoading = false;
        });
      } catch (e) {
        webOpusDecoderLoading = false;
      }
      return false;
    }

    function decodeOpusPacket(u8) {
      if (!ensureWebOpusDecoder() || !webOpusDecoder) return null;
      try {
        const res = webOpusDecoder.decodeFrame(u8.subarray(2));
        if (res && res.channelData && res.channelData.length > 0 && res.samplesDecoded > 0) {
          return { samples: res.channelData[0].subarray(0, res.samplesDecoded), sampleRate: res.sampleRate || 16000 };
        }
      } catch (e) {}
      return null;
    }

    let webOpusEncoder = null;
    let webOpusEncoderFailed = false;
    let webOpusTxAccum = new Int16Array(640);
    let webOpusTxAccumLen = 0;
    let webOpusTxTimestampUs = 0;

    function ensureWebOpusEncoder() {
      if (webOpusEncoderFailed || typeof AudioEncoder === "undefined" || typeof AudioData === "undefined") return null;
      if (webOpusEncoder && webOpusEncoder.state === "configured") return webOpusEncoder;
      if (webOpusEncoder && webOpusEncoder.state === "closed") webOpusEncoder = null;
      if (!webOpusEncoder) {
        try {
          webOpusEncoder = new AudioEncoder({
            output: (chunk) => {
              if (!ws || ws.readyState !== WebSocket.OPEN) return;
              const pkt = new Uint8Array(2 + chunk.byteLength);
              pkt[0] = 0x4B; // 'K'
              pkt[1] = 0x4F; // 'O'
              chunk.copyTo(pkt.subarray(2));
              ws.send(pkt.buffer);
            },
            error: () => {
              webOpusEncoderFailed = true;
              webOpusEncoder = null;
            }
          });
          webOpusEncoder.configure({
            codec: "opus",
            sampleRate: 16000,
            numberOfChannels: 1,
            bitrate: 48000,
            opus: { application: "voip", frameDuration: 40000 }
          });
        } catch (e) {
          webOpusEncoderFailed = true;
          webOpusEncoder = null;
        }
      }
      return (webOpusEncoder && webOpusEncoder.state === "configured") ? webOpusEncoder : null;
    }

    function sendEncodedAudioPcm16(pcm16) {
      if (!ws || ws.readyState !== WebSocket.OPEN || !pcm16 || pcm16.length === 0) return;
      const enc = ensureWebOpusEncoder();
      if (!enc) {
        ws.send(encodeMulawPacket(pcm16).buffer);
        return;
      }
      let offset = 0;
      while (offset < pcm16.length) {
        const take = Math.min(640 - webOpusTxAccumLen, pcm16.length - offset);
        webOpusTxAccum.set(pcm16.subarray(offset, offset + take), webOpusTxAccumLen);
        webOpusTxAccumLen += take;
        offset += take;
        if (webOpusTxAccumLen === 640) {
          try {
            const ad = new AudioData({
              format: "s16",
              sampleRate: 16000,
              numberOfFrames: 640,
              numberOfChannels: 1,
              timestamp: webOpusTxTimestampUs,
              data: webOpusTxAccum
            });
            webOpusTxTimestampUs += 40000;
            enc.encode(ad);
            ad.close();
          } catch (e) {
            webOpusEncoderFailed = true;
            ws.send(encodeMulawPacket(webOpusTxAccum).buffer);
          }
          webOpusTxAccumLen = 0;
        }
      }
    }

    const IMA_INDEX_TABLE = [-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8];
    const IMA_STEP_TABLE = [
      7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
      34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143,
      157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
      724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
      3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
      15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
    ];

    function isAdpcm8kPacket(u8) {
      return u8 && u8.length >= 6 && u8[0] === 0x4B && u8[1] === 0x38;
    }

    function decodeAdpcm8kPacket(u8) {
      let predictor = (u8[3] << 8) | u8[2];
      if (predictor & 0x8000) predictor -= 0x10000;
      let index = Math.max(0, Math.min(88, u8[4]));
      let prevSample = predictor;
      const payloadBytes = u8.length - 5;
      const out = new Int16Array(payloadBytes * 4);
      let outIdx = 0;
      for (let b = 0; b < payloadBytes; b++) {
        const byteVal = u8[5 + b];
        for (let half = 0; half < 2; half++) {
          const nibble = half === 0 ? (byteVal & 0x0F) : ((byteVal >> 4) & 0x0F);
          const step = IMA_STEP_TABLE[index];
          let vpdiff = step >> 3;
          if (nibble & 4) vpdiff += step;
          if (nibble & 2) vpdiff += step >> 1;
          if (nibble & 1) vpdiff += step >> 2;
          predictor = (nibble & 8) ? (predictor - vpdiff) : (predictor + vpdiff);
          if (predictor > 32767) predictor = 32767;
          else if (predictor < -32768) predictor = -32768;
          index = Math.max(0, Math.min(88, index + IMA_INDEX_TABLE[nibble]));
          out[outIdx++] = (prevSample + predictor) >> 1;
          out[outIdx++] = predictor;
          prevSample = predictor;
        }
      }
      return out;
    }

    function isAdpcmPacket(u8) {
      return u8 && u8.length >= 6 && u8[0] === 0x4B && u8[1] === 0x41;
    }

    function decodeAdpcmPacket(u8) {
      let predictor = (u8[3] << 8) | u8[2];
      if (predictor & 0x8000) predictor -= 0x10000;
      let index = Math.max(0, Math.min(88, u8[4]));
      const payloadBytes = u8.length - 5;
      const out = new Int16Array(payloadBytes * 2);
      let outIdx = 0;
      for (let b = 0; b < payloadBytes; b++) {
        const byteVal = u8[5 + b];
        for (let half = 0; half < 2; half++) {
          const nibble = half === 0 ? (byteVal & 0x0F) : ((byteVal >> 4) & 0x0F);
          const step = IMA_STEP_TABLE[index];
          let vpdiff = step >> 3;
          if (nibble & 4) vpdiff += step;
          if (nibble & 2) vpdiff += step >> 1;
          if (nibble & 1) vpdiff += step >> 2;
          predictor = (nibble & 8) ? (predictor - vpdiff) : (predictor + vpdiff);
          if (predictor > 32767) predictor = 32767;
          else if (predictor < -32768) predictor = -32768;
          index = Math.max(0, Math.min(88, index + IMA_INDEX_TABLE[nibble]));
          out[outIdx++] = predictor;
        }
      }
      return out;
    }

    function isMulawPacket(u8) {
      return u8 && u8.length >= 3 && u8[0] === 0x4B && u8[1] === 0x55;
    }

    function encodeMulawPacket(int16Arr) {
      const n = int16Arr.length;
      if (n <= 0) return new Uint8Array(0);
      const out = new Uint8Array(2 + n);
      out[0] = 0x4B; // 'K'
      out[1] = 0x55; // 'U'
      for (let i = 0; i < n; i++) {
        out[2 + i] = linearToMulaw(int16Arr[i]);
      }
      return out;
    }

    function decodeMulawPacket(u8) {
      const n = u8.length - 2;
      if (n <= 0) return new Int16Array(0);
      const out = new Int16Array(n);
      for (let i = 0; i < n; i++) {
        out[i] = MULAW_DECODE_TABLE[u8[2 + i]];
      }
      return out;
    }



    let micStream = null;

    let micSource = null;

    let micProcessor = null;

    let micGain = null;

    let micPermissionGranted = false;

    let testAudioInterval = null;



    function getAudioContext() {

      try {

        if (!audioCtx) {

          const AudioContextClass = window.AudioContext || window.webkitAudioContext;

          if (AudioContextClass) {

            audioCtx = new AudioContextClass();

            rxDeGritFilter = audioCtx.createBiquadFilter();
            rxDeGritFilter.type = "lowpass";
            rxDeGritFilter.frequency.value = 3200;
            rxDeGritFilter.Q.value = -3.0103; // 2nd-Order Butterworth LPF (-3.01 dB = Q 0.7071) ลบรอยหยักขั้นบันได u-law เหมือนฝั่ง Android

            rxGainNode = audioCtx.createGain();

            rxGainNode.gain.value = audioSpeakerGain;

            rxDeGritFilter.connect(rxGainNode);

            rxGainNode.connect(audioCtx.destination);

          }

        }

        if (audioCtx && audioCtx.state === 'suspended') {

          audioCtx.resume().catch(() => {});

        }

      } catch(e) {

        console.warn("getAudioContext error:", e);

      }

      return audioCtx;

    }



    // Unlock Web Audio immediately on first user interaction

    window.addEventListener("click", () => { getAudioContext(); }, { once: true });

    window.addEventListener("touchstart", () => { getAudioContext(); }, { once: true });



    function showToast(msg, durationMs = 4000) {

      const t = document.getElementById("toast-banner");

      if (!t) return;

      t.innerHTML = msg;

      t.style.display = "block";

      clearTimeout(t._timer);

      t._timer = setTimeout(() => { t.style.display = "none"; }, durationMs);

    }



    function updateMicUI(status, text) {

      const btn = document.getElementById("btn-mic-toggle");

      const icon = document.getElementById("mic-status-icon");

      const label = document.getElementById("mic-status-text");

      if (!btn) return;



      btn.classList.remove("ready", "capturing");

      if (status === "ready") {

        btn.classList.add("ready");

        if (icon) icon.innerText = "🎤";

        if (label) label.innerText = text || "ไมค์พร้อม";

      } else if (status === "capturing") {

        btn.classList.add("capturing");

        if (icon) icon.innerText = "🔴";

        if (label) label.innerText = text || "กำลังส่งเสียง";

      } else if (status === "fallback") {

        if (icon) icon.innerText = "📻";

        if (label) label.innerText = text || "เสียงจำลอง";

      } else {

        if (icon) icon.innerText = "🎤";

        if (label) label.innerText = text || "ขอสิทธิ์ไมค์";

      }

    }



    async function initMicrophone(interactive = false) {

      // สำหรับแอป Android Native: ใช้ไมค์ Native (AudioEngine.kt) โดยตรงเท่านั้น
      // ห้ามเปิด navigator.mediaDevices.getUserMedia ใน WebView เพราะจะทำให้ Android สลับเข้าโหมด MODE_IN_COMMUNICATION
      // และเปิดวงจรตัดเสียงสะท้อน (Hardware AEC / Audio Ducking) ซึ่งจะกดหรี่ความดังเสียงลำโพงตอนรับวิทยุ (RADIO_RX)
      if (window.NativeBridge || window.IS_NATIVE_ANDROID) {
        if (micStream) {
          try {
            micStream.getTracks().forEach(t => t.stop());
          } catch (e) {}
          micStream = null;
        }
        micPermissionGranted = true;
        let micName = "ไมค์ Native";
        try {
          if (window.NativeBridge && typeof window.NativeBridge.getActiveMicName === "function") {
            micName = window.NativeBridge.getActiveMicName() || "ไมค์ Native";
          }
        } catch (e) {}
        updateMicUI("ready", micName);
        if (interactive) showToast(`✓ ไมโครโฟนพร้อมใช้งาน (${micName})`);
        return true;
      }

      if (micPermissionGranted && micStream) {

        let readyMicLabel = undefined;
        try {
          if (window.NativeBridge && typeof window.NativeBridge.getActiveMicName === "function") {
            readyMicLabel = window.NativeBridge.getActiveMicName() || undefined;
          }
        } catch (e) {}
        updateMicUI("ready", readyMicLabel);

        if (interactive) showToast("✓ ไมโครโฟนพร้อมใช้งานอยู่แล้ว (Live Mic Active)");

        return true;

      }



      const isSecure = (window.isSecureContext === true);

      const hasMediaDevices = (navigator.mediaDevices && typeof navigator.mediaDevices.getUserMedia === 'function');



      // ตรวจสอบความปลอดภัยระดับเบราว์เซอร์

      if (!hasMediaDevices) {

        updateMicUI("fallback");

        if (interactive) {

          const currentOrigin = window.location.origin;

          alert(`⚠️ ทำไมถึงยังใช้ไมค์สดไม่ได้?\n\nสถานะเบราว์เซอร์:\n• window.isSecureContext: ${isSecure}\n• navigator.mediaDevices: ${navigator.mediaDevices ? 'มี' : 'ไม่มี (ถูก Chrome บล็อก)'}\n\nสาเหตุ:\nการกด 'อนุญาต' ใน Site Settings ของ Chrome อย่างเดียวไม่เพียงพอ เพราะ Chrome จะปิดกั้น API ไมค์ทั้งหมดบน HTTP (LAN IP) ทันที\n\nวิธีเปิดใช้งานไมค์จริงบน Chrome (ทำครั้งเดียว):\n1. เปิดแท็บใหม่ พิมพ์: chrome://flags/#unsafely-treat-insecure-origin-as-secure\n2. เปลี่ยนเป็น [ Enabled ]\n3. ในกล่องข้อความ ให้พิมพ์ URL นี้พอดี:\n   ${currentOrigin}\n4. กดปุ่มสีฟ้า [ Relaunch ] ด้านล่างขวา เพื่อรีสตาร์ท Chrome\n5. กลับมาที่หน้านี้ แล้วกด 'ขอสิทธิ์ไมค์' อีกครั้ง จะมีหน้าต่างขึ้นมาให้กด Allow ครับ`);

        } else {

          showToast("📻 กำลังใช้เสียงจำลอง (เนื่องจาก Chrome บล็อกไมค์บน HTTP - แตะปุ่มไมค์เพื่อดูวิธีแก้)", 5000);

        }

        return false;

      }



      try {

        const ctx = getAudioContext();

        if (ctx.state === 'suspended') {

          await ctx.resume();

        }



        const stream = await navigator.mediaDevices.getUserMedia({

          audio: {

            channelCount: 1,

            echoCancellation: true,

            noiseSuppression: true,

            autoGainControl: true

          }

        });



        micStream = stream;

        micSource = ctx.createMediaStreamSource(stream);

        // ScriptProcessorNode ขนาด 1024 (~21ms @ 48kHz -> ~682 bytes) ขนาดเล็กกว่า MTU ไม่ถูก TCP แยกชิ้นส่วน

        micProcessor = ctx.createScriptProcessor(1024, 1, 1);

        micGain = ctx.createGain();

        micGain.gain.value = 0; // ปิด monitor เสียงตัวเองป้องกันหอน



        let dcFilter = 0, dcLastIn = 0;

        micProcessor.onaudioprocess = (e) => {

          if (!isTxActive || !ws || ws.readyState !== WebSocket.OPEN) return;

          if (ws.bufferedAmount > 4096) return;



          const inBuf = e.inputBuffer.getChannelData(0);

          const inRate = ctx.sampleRate;

          const outRate = 16000;

          const ratio = inRate / outRate;

          const outLen = Math.floor(inBuf.length / ratio);

          const pcm16 = new Int16Array(outLen);



          let sumSquare = 0;

          for (let i = 0; i < outLen; i++) {

            const srcPos = i * ratio;

            const idx0 = Math.floor(srcPos);

            const frac = srcPos - idx0;

            const s0 = inBuf[idx0];

            const s1 = (idx0 + 1 < inBuf.length) ? inBuf[idx0 + 1] : s0;

            let s = s0 + frac * (s1 - s0);



            // DC Blocker filter กรองสัญญาณเสียงฮัม 0Hz ของไมค์มือถือ

            dcFilter = s - dcLastIn + 0.995 * dcFilter;

            dcLastIn = s;

            s = dcFilter * audioMicGain; // Pre-amp Mic Gain Boost



            sumSquare += s * s;

            let clamped = s;

            if (clamped > 1.0) clamped = 1.0;

            else if (clamped < -1.0) clamped = -1.0;

            pcm16[i] = clamped < 0 ? clamped * 32768 : clamped * 32767;

          }



          // คำนวณความดัง RMS สำหรับ S-Meter และหน้าจอ Spectrum

          const rms = Math.sqrt(sumSquare / outLen);

          const bars = Math.min(12, Math.max(7, Math.floor(rms * 40) + 7));

          setSMeter(bars);



          // ส่งไบนารีสตรีมเสียง PCM 16-bit 16kHz (256 kbps คมชัดไร้ noise) ไปยัง ESP32-S3

          ws.send(pcm16.buffer);

        };



        micSource.connect(micProcessor);

        micProcessor.connect(micGain);

        micGain.connect(ctx.destination);



        micPermissionGranted = true;

        let readyMicLabel = undefined;
        try {
          if (window.NativeBridge && typeof window.NativeBridge.getActiveMicName === "function") {
            readyMicLabel = window.NativeBridge.getActiveMicName() || undefined;
          }
        } catch (e) {}
        updateMicUI("ready", readyMicLabel);

        showToast("✓ เปิดไมโครโฟนสดเรียบร้อยแล้ว! พร้อมส่งเสียงออกอากาศ", 4000);

        return true;

      } catch (err) {

        console.warn("Microphone access error:", err);

        updateMicUI("fallback");

        if (interactive) {

          alert(`⚠️ เกิดข้อผิดพลาดขณะเปิดไมค์:\n${err.name}: ${err.message}\n\nคำแนะนำ:\n• ตรวจสอบว่ามีอุปกรณ์ไมโครโฟนต่ออยู่\n• ตรวจสอบว่าไม่มีโปรแกรมอื่น (เช่น Zoom, Discord) แย่งใช้ไมค์แบบ Exclusive`);

        } else {

          showToast("⚠️ ไมค์เกิดข้อผิดพลาด (" + err.name + ") ระบบสลับใช้เสียงทดสอบ", 4500);

        }

        return false;

      }

    }



    function toggleMicPermission() {

      initMicrophone(true);

    }



    function startSyntheticTx() {

      if (testAudioInterval) return;

      const targetRate = 16000;

      const chunkSamples = 960; // 60ms chunks (16.6 packets/sec instead of 50/sec) to avoid flooding ESP32 AsyncTCP buffer

      let phase = 0;

      testAudioInterval = setInterval(() => {

        if (!isTxActive || !ws || ws.readyState !== WebSocket.OPEN) {

          clearInterval(testAudioInterval);

          testAudioInterval = null;

          return;

        }

        if (ws && ws.bufferedAmount > 8192) return;

        const pcm16 = new Int16Array(chunkSamples);

        const freq = 880 + Math.sin(Date.now() * 0.015) * 120;

        const inc = (2 * Math.PI * freq) / targetRate;

        for (let i = 0; i < chunkSamples; i++) {

          phase += inc;

          pcm16[i] = Math.sin(phase) * 16000;

        }

        ws.send(pcm16.buffer);

      }, 60);

    }



    function playIncomingAudioChunk(arrayBuffer) {

      if (!isLoggedIn) return; // ไม่เล่นเสียงหากยังไม่ได้ล็อกอินเข้าใช้งาน

      if (isTxActive || isPttPressed) return; // ไม่เล่นเสียงซ้อนตอนที่ตัวเองกำลังส่งคีย์ (Simplex Half-Duplex)



      try {

        const ctx = getAudioContext();

        if (!ctx) return;

      const u8View = new Uint8Array(arrayBuffer);
      const int16View = isAdpcm8kPacket(u8View)
        ? decodeAdpcm8kPacket(u8View)
        : (isAdpcmPacket(u8View)
          ? decodeAdpcmPacket(u8View)
          : (isMulawPacket(u8View) ? decodeMulawPacket(u8View) : new Int16Array(arrayBuffer)));
      const numSamples = int16View.length;
      if (numSamples === 0) return;

      const sampleRate = 16000;
      const float32 = new Float32Array(numSamples);
      let sumSquare = 0;
      for (let i = 0; i < numSamples; i++) {
        const s = int16View[i] / 32768.0;
        float32[i] = s;
        sumSquare += s * s;
      }



      // ปรับเข็ม S-Meter ตามความดังเสียงที่ได้รับเข้ามา

      const rms = Math.sqrt(sumSquare / numSamples);

      const bars = Math.min(12, Math.max(1, Math.floor(rms * 45)));

      setSMeter(bars);



      // กระตุ้นกราฟสเปกตรัม Spectrum / Waterfall ในธีม Scope

      if (currentTheme === "scope") {

        const mid = Math.floor(NUM_BINS / 2);

        for (let d = -6; d <= 6; d++) {

          const idx = mid + d;

          if (idx >= 0 && idx < NUM_BINS) {

            spectrumData[idx] = Math.min(95, spectrumData[idx] + rms * 85 * Math.exp(-Math.abs(d) / 2.2));

          }

        }

      }



      // หากปิดเสียงลำโพงชั่วคราว (Mute) เพื่อดูแค่ S-meter ให้ข้ามการเล่นเสียงออกลำโพง
      if (isSpeakerMuted) return;

      // เล่นเสียงผ่าน Web Audio buffer scheduler ป้องกันเสียงสะดุด

      const audioBuffer = ctx.createBuffer(1, numSamples, sampleRate);

      audioBuffer.getChannelData(0).set(float32);



      const source = ctx.createBufferSource();

      source.buffer = audioBuffer;

      source.connect(rxDeGritFilter || rxGainNode);



      const now = ctx.currentTime;

      const JITTER_BUFFER = 0.11; // บัฟเฟอร์ 110ms รองรับความแปรปรวน Wi-Fi ป้องกันเสียงกระพือ

      if (nextRxPlayTime < now) {

        // หากบัฟเฟอร์ขาดช่วง ให้ตั้งเวลาเริ่มต้นใหม่ที่ now + 110ms

        nextRxPlayTime = now + JITTER_BUFFER;

      } else if (nextRxPlayTime > now + 0.35) {

        // Auto Catch-Up: หากเกิดจังหวะ Wi-Fi อั้นแล้วแพ็กเก็ตทะลักเข้ามาเกิน 350ms ให้ดึงเวลาเล่นกลับมาที่ 110ms ทันทีเพื่อไม่ให้ดีเลย์สะสม

        nextRxPlayTime = now + JITTER_BUFFER;

      }

      source.start(nextRxPlayTime);

      nextRxPlayTime += audioBuffer.duration;

      } catch(e) {}

    }



    // สำหรับแอป Android Native: รับค่าความดังเสียงจริงจาก Kotlin เพื่อขยับเข็ม S-Meter และ Spectrum

    window.onNativeAudioLevel = function(bars, rms) {

      if (!isLoggedIn) return;

      if (isTxActive || isPttPressed) return;

      setSMeter(bars);

      if (currentTheme === "scope") {

        const mid = Math.floor(NUM_BINS / 2);

        for (let d = -6; d <= 6; d++) {

          const idx = mid + d;

          if (idx >= 0 && idx < NUM_BINS) {

            spectrumData[idx] = Math.min(95, spectrumData[idx] + (rms || 0.1) * 85 * Math.exp(-Math.abs(d) / 2.2));

          }

        }

      }

    };



    function playStartFx(forceMode) {

      try {

        const mode = forceMode || pttStartTone;

        if (!mode || mode === "none") return;



        if (mode === "custom") {

          if (customStartAudio) {

            const snd = new Audio(customStartAudio);

            snd.play().catch(e => console.warn(e));

          } else {

            alert("ยังไม่ได้เลือกไฟล์เสียงต้นคีย์ กรุณากดปุ่ม 'นำเข้าไฟล์'");

          }

          return;

        }



        const ctx = getAudioContext();

        if (!ctx) return;

        const dest = rxGainNode || ctx.destination;

        const now = ctx.currentTime;

        if (mode === "zello_start") {

          const osc = ctx.createOscillator();

          const gain = ctx.createGain();

          osc.connect(gain); gain.connect(dest);

          osc.frequency.setValueAtTime(650, now);

          osc.frequency.exponentialRampToValueAtTime(880, now + 0.04);

          gain.gain.setValueAtTime(0.12, now);

          gain.gain.setValueAtTime(0.01, now + 0.05);

          gain.gain.setValueAtTime(0.12, now + 0.06);

          osc.frequency.setValueAtTime(950, now + 0.06);

          osc.frequency.exponentialRampToValueAtTime(1200, now + 0.1);

          gain.gain.exponentialRampToValueAtTime(0.001, now + 0.12);

          osc.start(now); osc.stop(now + 0.13);

        } else if (mode === "motorola_beep") {

          const osc = ctx.createOscillator();

          const gain = ctx.createGain();

          osc.connect(gain); gain.connect(dest);

          osc.frequency.setValueAtTime(1150, now);

          gain.gain.setValueAtTime(0.1, now);

          gain.gain.exponentialRampToValueAtTime(0.001, now + 0.07);

          osc.start(now); osc.stop(now + 0.08);

        } else if (mode === "police_chime") {

          const osc = ctx.createOscillator();

          const gain = ctx.createGain();

          osc.connect(gain); gain.connect(dest);

          osc.frequency.setValueAtTime(1400, now);

          gain.gain.setValueAtTime(0.08, now);

          gain.gain.exponentialRampToValueAtTime(0.001, now + 0.05);

          osc.start(now); osc.stop(now + 0.06);

        }

      } catch(e) {

        console.warn("playStartFx error:", e);

      }

    }



    function playEndFx(forceMode) {

      try {

        const mode = forceMode || pttEndTone;

        if (!mode || mode === "none") return;



        if (mode === "custom") {

          if (customEndAudio) {

            const snd = new Audio(customEndAudio);

            snd.play().catch(e => console.warn(e));

          } else {

            alert("ยังไม่ได้เลือกไฟล์เสียงท้ายคีย์ กรุณากดปุ่ม 'นำเข้าไฟล์'");

          }

          return;

        }



        const ctx = getAudioContext();

        if (!ctx) return;

        const dest = rxGainNode || ctx.destination;

        const now = ctx.currentTime;

        if (mode === "squelch_tail") {

          const bufferSize = ctx.sampleRate * 0.08;

          const buffer = ctx.createBuffer(1, bufferSize, ctx.sampleRate);

          const data = buffer.getChannelData(0);

          for (let i = 0; i < bufferSize; i++) data[i] = Math.random() * 2 - 1;

          const noise = ctx.createBufferSource();

          noise.buffer = buffer;

          const filter = ctx.createBiquadFilter();

          filter.type = "bandpass";

          filter.frequency.value = 1800;

          const gain = ctx.createGain();

          gain.gain.setValueAtTime(0.12, now);

          gain.gain.exponentialRampToValueAtTime(0.001, now + 0.07);

          noise.connect(filter); filter.connect(gain); gain.connect(dest);

          noise.start(now); noise.stop(now + 0.08);

        } else if (mode === "zello_end") {

          const osc = ctx.createOscillator();

          const gain = ctx.createGain();

          osc.connect(gain); gain.connect(dest);

          osc.frequency.setValueAtTime(900, now);

          osc.frequency.exponentialRampToValueAtTime(600, now + 0.06);

          gain.gain.setValueAtTime(0.1, now);

          gain.gain.exponentialRampToValueAtTime(0.001, now + 0.07);

          osc.start(now); osc.stop(now + 0.08);

        } else if (mode === "motorola_end") {

          const osc = ctx.createOscillator();

          const gain = ctx.createGain();

          osc.connect(gain); gain.connect(dest);

          osc.frequency.setValueAtTime(2475, now);

          gain.gain.setValueAtTime(0.08, now);

          gain.gain.exponentialRampToValueAtTime(0.001, now + 0.05);

          osc.start(now); osc.stop(now + 0.055);

        } else if (mode === "short_beep") {

          const osc = ctx.createOscillator();

          const gain = ctx.createGain();

          osc.connect(gain); gain.connect(dest);

          osc.frequency.setValueAtTime(800, now);

          gain.gain.setValueAtTime(0.06, now);

          gain.gain.exponentialRampToValueAtTime(0.001, now + 0.04);

          osc.start(now); osc.stop(now + 0.045);

        }

      } catch(e) {

        console.warn("playEndFx error:", e);

      }

    }



    // ------------------------------------------------------------------------

    // MEMORY CHANNELS & SYNCHRONIZED FREQUENCY STATE

    // ------------------------------------------------------------------------

    let MEMORY_CHANNELS = [

      { ch: "1", freq: "145.000", power: "HIGH" },

      { ch: "2", freq: "144.900", power: "HIGH" },

      { ch: "3", freq: "145.675", power: "HIGH" },

      { ch: "4", freq: "144.925", power: "HIGH" },

      { ch: "5", freq: "145.500", power: "HIGH" }

    ];

    let memIdx = 0;
    let memoryChannelsDirty = false;



    function formatFrequencyString(rawFreq) {
      if (!rawFreq) return "145.000";
      let clean = rawFreq.toString().trim().replace(/[^\d.]/g, "");
      if (!clean) return "145.000";
      let parts = clean.split(".");
      let mhz = parts[0] || "145";
      let decimals = parts.length > 1 ? parts.slice(1).join("") : "000";
      if (decimals.length < 3) {
        decimals = decimals.padEnd(3, "0");
      }
      return `${mhz}.${decimals}`;
    }

    function parseFreqParts(freqStr) {
      let clean = (freqStr || "").toString().trim().replace(/[^\d.]/g, "");
      if (!clean) clean = "145.000";
      let parts = clean.split(".");
      let mhz = parts[0] || "145";
      let rest = parts.length > 1 ? parts.slice(1).join("") : "000";
      let khz = rest.slice(0, 3).padEnd(3, "0");
      let hz = "00";
      if (rest.length > 3) {
        let sub = rest.slice(3, 5);
        if (sub.length === 1) {
          hz = sub + "0";
        } else {
          hz = sub;
        }
      }
      let fullFreq = `${mhz}.${khz}`;
      return { mhz, khz, hz, freq: fullFreq };
    }



    function displayDirectFrequency(ch, freq, power) {
      const parsed = parseFreqParts(freq || "145.000");
      const displayCh = /^\d+$/.test(ch) ? String(parseInt(ch, 10)) : ch;
      const cTagPwr = document.getElementById("c-tag-power");
      if (cTagPwr) {
        cTagPwr.innerText = (power || "HIGH").toString().toUpperCase();
        cTagPwr.classList.add("active");
      }
      const cfLarge = document.getElementById("classic-freq-large");
      if (cfLarge) cfLarge.innerText = parsed.freq;
      const cfSmall = document.getElementById("classic-freq-small");
      if (cfSmall) cfSmall.innerText = parsed.hz;
      const cfCh = document.getElementById("classic-ch-num");
      if (cfCh) cfCh.innerHTML = `<span class="lcd-mem-badge">M</span><span style="display:inline-block; min-width:30px; text-align:right;">${displayCh}</span>`;
      const mMhz = document.getElementById("main-mhz");
      if (mMhz) mMhz.innerText = parsed.mhz;
      const mKhz = document.getElementById("main-khz");
      if (mKhz) mKhz.innerText = parsed.khz;
      const mHz = document.getElementById("main-hz");
      if (mHz) mHz.innerText = parsed.hz;
    }

    let lastKnownStationActiveData = null;

    function applyActiveChannelFromStation(data) {
      if (!data) return;
      lastKnownStationActiveData = data;
      const targetCh = (data.ch !== undefined && data.ch !== null) ? String(data.ch).trim() : "";
      const targetIdx = (typeof data.idx === "number") ? data.idx : parseInt(data.idx, 10);
      const targetFreq = data.freq ? formatFrequencyString(data.freq) : "";
      const targetPwr = data.power ? String(data.power).toUpperCase() : "";

      let matchedIdx = -1;
      if (Array.isArray(MEMORY_CHANNELS) && MEMORY_CHANNELS.length > 0) {
        // 1. ค้นหาตามเลขช่อง (Channel Number/Name) ก่อนเป็นหลัก
        if (targetCh) {
          const normTarget = targetCh.replace(/^0+/, "") || "0";
          for (let i = 0; i < MEMORY_CHANNELS.length; i++) {
            const itemCh = (MEMORY_CHANNELS[i].ch !== undefined ? MEMORY_CHANNELS[i].ch : (i + 1)).toString().trim();
            const normItem = itemCh.replace(/^0+/, "") || "0";
            if (itemCh === targetCh || normItem === normTarget || parseInt(itemCh, 10) === parseInt(targetCh, 10)) {
              matchedIdx = i;
              break;
            }
          }
        }
        // 2. หากไม่พบตามเลขช่อง จึงใช้ index สำรอง
        if (matchedIdx === -1 && !isNaN(targetIdx) && targetIdx >= 0 && targetIdx < MEMORY_CHANNELS.length) {
          matchedIdx = targetIdx;
        }
      }

      if (matchedIdx !== -1) {
        memIdx = matchedIdx;
        updateFrequencyUI();
        highlightMemoryRow(matchedIdx);
      } else if (targetCh) {
        // หากยังไม่มีช่องนี้ใน MEMORY_CHANNELS (เช่น กำลังซิงค์ไฟล์) ให้แสดงค่าเป้าหมายขึ้นจอทันที ไม่แสดง CH 0
        displayDirectFrequency(targetCh, targetFreq, targetPwr);
        if (typeof syncMemoryChannelsFromStation === "function") {
          syncMemoryChannelsFromStation(true);
        }
      }

      const quickSelect = document.getElementById("select-quick-active-ch");
      if (quickSelect && targetCh) {
        quickSelect.value = targetCh;
      }

      const calBadge = document.getElementById("ch-ocr-status-badge");
      if (calBadge && targetCh) {
        calBadge.innerText = `ล็อกช่อง CH ${targetCh} แล้ว`;
        calBadge.style.background = "#065f46";
        calBadge.style.color = "#34d399";
      }

      try {
        if (targetCh) {
          localStorage.setItem("kclink_calibrated_ch", targetCh);
          localStorage.setItem("kclink_current_mem_ch", targetCh);
        }
        if (matchedIdx !== -1) {
          localStorage.setItem("kclink_current_mem_idx", matchedIdx);
        }
      } catch(e) {}
    }

    let isSyncingMemChannels = false;
    async function syncMemoryChannelsFromStation(forceRender = false, customBaseUrl = null) {
      if (isSyncingMemChannels && !forceRender) return;
      isSyncingMemChannels = true;
      try {
        const baseUrl = customBaseUrl || getStationHttpBaseUrl();
        const res = await fetch(`${baseUrl}/api/memory_channels?t=${Date.now()}`, { mode: "cors" });
        if (res.ok) {
          const data = await res.json();
          const memContainer = document.getElementById("memory-channels-container");
          const isEditingMem = (memContainer && memContainer.contains(document.activeElement)) || memoryChannelsDirty;
          if (!isEditingMem && Array.isArray(data) && data.length > 0) {
            MEMORY_CHANNELS = data;
            memoryChannelsDirty = false;
            try {
              localStorage.setItem("kclink_memory_channels", JSON.stringify(MEMORY_CHANNELS));
            } catch (e) {}
          }
        }

        // ดึงตำแหน่งช่องปัจจุบันที่บันทึกไว้ใน NVS ของ ESP32
        try {
          const actRes = await fetch(`${baseUrl}/api/memory_channels/active?t=${Date.now()}`, { mode: "cors" });
          if (actRes.ok) {
            const actData = await actRes.json();
            if (actData && (actData.ch || actData.idx !== undefined)) {
              applyActiveChannelFromStation(actData);
            }
          }
        } catch (e) {}

        updateFrequencyUI();
        if (forceRender || (document.getElementById("settings-modal") && document.getElementById("settings-modal").classList.contains("open"))) {
          renderMemoryChannelsUI();
        }
        console.log(`[MEM_CH] Synced ${MEMORY_CHANNELS.length} channels & active state from central station:`, MEMORY_CHANNELS);
      } catch (e) {
        console.warn("[MEM_CH] syncMemoryChannelsFromStation error:", e.message);
      } finally {
        isSyncingMemChannels = false;
      }
    }

    function loadMemoryChannelsFromStorage() {
      try {
        const stored = localStorage.getItem("kclink_memory_channels");
        if (stored) {
          const parsed = JSON.parse(stored);
          if (Array.isArray(parsed) && parsed.length > 0) {
            MEMORY_CHANNELS = parsed;
          }
        }
        const savedIdx = localStorage.getItem("kclink_current_mem_idx");
        if (savedIdx !== null && !isNaN(parseInt(savedIdx, 10))) {
          memIdx = parseInt(savedIdx, 10);
        }
      } catch (e) {
        console.warn("loadMemoryChannels error:", e);
      }
      syncMemoryChannelsFromStation(false);
    }

    let memChSaveDebounceTimer = null;
    function debouncedSaveMemoryChannelsToStation() {
      try {
        localStorage.setItem("kclink_memory_channels", JSON.stringify(MEMORY_CHANNELS));
      } catch (e) {}
      if (memChSaveDebounceTimer) clearTimeout(memChSaveDebounceTimer);
      memChSaveDebounceTimer = setTimeout(() => {
        saveMemoryChannelsToStorage(true);
      }, 400);
    }


    function saveMemoryChannelsToStorage(syncStation = true) {

      if (memChSaveDebounceTimer) {

        clearTimeout(memChSaveDebounceTimer);

        memChSaveDebounceTimer = null;

      }

      try {

        localStorage.setItem("kclink_memory_channels", JSON.stringify(MEMORY_CHANNELS));

      } catch (e) {}



      if (syncStation) {

        try {

          const baseUrl = getStationHttpBaseUrl();

          const params = new URLSearchParams();

          params.append("channels", JSON.stringify(MEMORY_CHANNELS));

          return fetch(`${baseUrl}/api/memory_channels`, {

            method: "POST",

            headers: { "Content-Type": "application/x-www-form-urlencoded" },

            body: params.toString(),

            mode: "cors"

          }).then(res => {

            if (res && res.ok) memoryChannelsDirty = false;

            return res;

          }).catch(() => {});

        } catch (e) {}

      }

      return Promise.resolve();

    }



    let activeMemRowIndex = -1;



    function highlightMemoryRow(index) {

      activeMemRowIndex = index;

      const container = document.getElementById("memory-channels-container");

      if (!container) return;

      const rows = container.querySelectorAll(".mem-ch-row");

      rows.forEach((r, idx) => {

        if (idx === index) {

          r.classList.add("highlight-row");

        } else {

          r.classList.remove("highlight-row");

        }

      });

    }



    function renderMemoryChannelsUI(force = false) {

      const container = document.getElementById("memory-channels-container");

      if (!container) return;

      const activeEl = document.activeElement;
      if (!force && activeEl && container.contains(activeEl) && (activeEl.tagName === "INPUT" || activeEl.tagName === "SELECT")) return;



      if (!MEMORY_CHANNELS || MEMORY_CHANNELS.length === 0) {

        container.innerHTML = `

          <div id="mem-ch-empty" style="text-align:center; color:#64748b; font-size:11px; padding:12px 6px;">

            ยังไม่มีช่อง Memory ที่บันทึกไว้<br>กดปุ่ม <b>"➕ เพิ่มช่อง"</b> ด้านบนเพื่อเพิ่มช่องแรก

          </div>

        `;

        return;

      }



      let html = "";

      MEMORY_CHANNELS.forEach((item, index) => {

        const chVal = (item.ch !== undefined ? item.ch : (index + 1)).toString();

        const freqVal = formatFrequencyString(item.freq || "145.000");

        const pwrVal = (item.power || "HIGH").toString().toUpperCase();



        html += `

          <div class="mem-ch-row ${index === activeMemRowIndex ? 'highlight-row' : ''}" data-index="${index}" onclick="highlightMemoryRow(${index})">

            <div style="display:flex; flex-direction:column; gap:2px; justify-content:center; align-items:center; width:22px; flex-shrink:0;">

              <button type="button" onclick="event.stopPropagation(); moveMemoryChannelRow(${index}, -1)" class="mem-btn-arrow" ${index === 0 ? 'disabled' : ''} title="เลื่อนขึ้น">▲</button>

              <button type="button" onclick="event.stopPropagation(); moveMemoryChannelRow(${index}, 1)" class="mem-btn-arrow" ${index === MEMORY_CHANNELS.length - 1 ? 'disabled' : ''} title="เลื่อนลง">▼</button>

            </div>

            <input type="text" class="form-input mem-ch-num" value="${escapeHtmlSafe(chVal)}" placeholder="1" style="width:38px; text-align:center; font-weight:700; color:#38bdf8; font-family:monospace; padding:3px; font-size:12px; height:32px; box-sizing:border-box; flex-shrink:0;" onfocus="highlightMemoryRow(${index})" onclick="highlightMemoryRow(${index})" oninput="highlightMemoryRow(${index}); memoryChannelsDirty = true;" onchange="onMemoryChannelChange()">

            <input type="text" class="form-input mem-ch-freq" value="${escapeHtmlSafe(freqVal)}" placeholder="145.000" style="flex:1; min-width:0; text-align:center; font-weight:700; color:#ffffff; font-family:monospace; padding:4px; font-size:12px; height:32px; box-sizing:border-box;" onfocus="highlightMemoryRow(${index})" onclick="highlightMemoryRow(${index})" oninput="highlightMemoryRow(${index}); memoryChannelsDirty = true;" onchange="onMemoryChannelChange()">

            <select class="form-select mem-ch-power" style="width:56px; font-size:10px; font-weight:700; color:#fbbf24; background:#0f172a; border-color:#334155; padding:3px 2px; height:32px; box-sizing:border-box; flex-shrink:0;" onfocus="highlightMemoryRow(${index})" onclick="highlightMemoryRow(${index})" onchange="highlightMemoryRow(${index}); onMemoryChannelChange()">

              <option value="HIGH" ${pwrVal === 'HIGH' ? 'selected' : ''}>HIGH</option>

              <option value="MID" ${pwrVal === 'MID' ? 'selected' : ''}>MID</option>

              <option value="MID-LOW" ${pwrVal === 'MID-LOW' ? 'selected' : ''}>MID-LOW</option>

              <option value="LOW" ${pwrVal === 'LOW' ? 'selected' : ''}>LOW</option>

            </select>

            <button type="button" onclick="event.stopPropagation(); removeMemoryChannelRow(${index})" class="profile-btn-del" title="ลบช่องนี้" style="width:26px; height:32px; padding:0; display:flex; align-items:center; justify-content:center; font-size:12px; cursor:pointer; flex-shrink:0;">

              🗑️

            </button>

          </div>

        `;

      });



      container.innerHTML = html;

      // อัปเดตรายการในเมนูดรอปดาวน์เลือกช่องปัจจุบัน
      const quickSelect = document.getElementById("select-quick-active-ch");
      if (quickSelect) {
        let optHtml = '<option value="">-- เลือกช่องปัจจุบัน --</option>';
        MEMORY_CHANNELS.forEach((item, idx) => {
          const chNum = (item.ch !== undefined ? item.ch : (idx + 1)).toString().trim();
          const freq = formatFrequencyString(item.freq || "145.000");
          const pwr = (item.power || "HIGH").toString().toUpperCase();
          const isSelected = (idx === memIdx);
          optHtml += `<option value="${chNum}" ${isSelected ? 'selected' : ''}>CH ${chNum} (${freq} MHz / ${pwr})</option>`;
        });
        quickSelect.innerHTML = optHtml;
      }

      // ซิงค์ค่าช่องที่ตั้งค่าไว้กับ badge
      const calInput = document.getElementById("input-current-active-ch");
      const calBadge = document.getElementById("ch-ocr-status-badge");
      const savedCalCh = localStorage.getItem("kclink_calibrated_ch");
      if (calInput && !calInput.value && savedCalCh) {
        calInput.value = savedCalCh;
      }
      if (calBadge) {
        if (savedCalCh) {
          calBadge.innerText = `ล็อกช่อง CH ${savedCalCh} แล้ว`;
          calBadge.style.background = "#065f46";
          calBadge.style.color = "#34d399";
        } else {
          calBadge.innerText = "ยังไม่ได้ตั้งค่า";
          calBadge.style.background = "#334155";
          calBadge.style.color = "#94a3b8";
        }
      }
    }



    function moveMemoryChannelRow(index, delta) {

      onMemoryChannelChange();

      const newIdx = index + delta;

      if (!MEMORY_CHANNELS || newIdx < 0 || newIdx >= MEMORY_CHANNELS.length) return;



      const temp = MEMORY_CHANNELS[index];

      MEMORY_CHANNELS[index] = MEMORY_CHANNELS[newIdx];

      MEMORY_CHANNELS[newIdx] = temp;



      if (memIdx === index) {

        memIdx = newIdx;

      } else if (memIdx === newIdx) {

        memIdx = index;

      }



      activeMemRowIndex = newIdx;



      saveMemoryChannelsToStorage(true);

      renderMemoryChannelsUI(true);

      updateFrequencyUI();



      setTimeout(() => {

        const container = document.getElementById("memory-channels-container");

        if (container) {

          const rows = container.querySelectorAll(".mem-ch-row");

          if (rows[newIdx]) {

            rows[newIdx].scrollIntoView({ behavior: "smooth", block: "nearest" });

          }

        }

      }, 50);

    }



    function addMemoryChannelRow() {

      let nextCh = 1;

      if (MEMORY_CHANNELS && MEMORY_CHANNELS.length > 0) {

        let maxCh = 0;

        MEMORY_CHANNELS.forEach(c => {

          let num = parseInt(c.ch, 10);

          if (!isNaN(num) && num > maxCh) maxCh = num;

        });

        nextCh = maxCh + 1;

      }

      const chStr = String(nextCh).padStart(2, "0");

      MEMORY_CHANNELS.push({

        ch: chStr,

        freq: "145.000",

        power: "HIGH"

      });

      activeMemRowIndex = MEMORY_CHANNELS.length - 1;

      saveMemoryChannelsToStorage(true);

      renderMemoryChannelsUI(true);

      updateFrequencyUI();



      const container = document.getElementById("memory-channels-container");

      if (container) {

        setTimeout(() => { container.scrollTop = container.scrollHeight; }, 60);

      }

    }



    function removeMemoryChannelRow(index) {

      if (!MEMORY_CHANNELS || index < 0 || index >= MEMORY_CHANNELS.length) return;

      MEMORY_CHANNELS.splice(index, 1);

      if (memIdx >= MEMORY_CHANNELS.length) {

        memIdx = Math.max(0, MEMORY_CHANNELS.length - 1);

      }

      if (activeMemRowIndex === index) {

        activeMemRowIndex = -1;

      } else if (activeMemRowIndex > index) {

        activeMemRowIndex--;

      }

      saveMemoryChannelsToStorage(true);

      renderMemoryChannelsUI(true);

      updateFrequencyUI();

    }



    function onMemoryChannelChange() {
      const container = document.getElementById("memory-channels-container");
      if (!container) return;
      const rows = container.querySelectorAll(".mem-ch-row");
      const updated = [];
      rows.forEach(r => {
        const numInput = r.querySelector(".mem-ch-num");
        const freqInput = r.querySelector(".mem-ch-freq");
        const pwrSelect = r.querySelector(".mem-ch-power");
        if (numInput && freqInput && pwrSelect) {
          const ch = numInput.value.trim() || "01";
          const freq = formatFrequencyString(freqInput.value.trim() || "145.000");
          const pwr = pwrSelect.value || "HIGH";
          updated.push({ ch: ch, freq: freq, power: pwr });
        }
      });
      if (updated.length > 0) {
        MEMORY_CHANNELS = updated;
        memoryChannelsDirty = true;
        updateFrequencyUI();
        debouncedSaveMemoryChannelsToStation();
      }
    }


    async function saveMemoryChannelsFromUI() {

      if (!memoryChannelsDirty) return;

      onMemoryChannelChange();

      await saveMemoryChannelsToStorage(true);

      memoryChannelsDirty = false;

    }



    function updateFrequencyUI() {

      if (!MEMORY_CHANNELS || MEMORY_CHANNELS.length === 0) {

        MEMORY_CHANNELS = [{ ch: "01", freq: "145.000", power: "HIGH" }];

      }

      if (memIdx >= MEMORY_CHANNELS.length) memIdx = 0;

      if (memIdx < 0) memIdx = MEMORY_CHANNELS.length - 1;



      const item = MEMORY_CHANNELS[memIdx] || { ch: "1", freq: "145.000", power: "HIGH" };

      const parsed = parseFreqParts(item.freq);

      const rawCh = (item.ch !== undefined ? item.ch : (memIdx + 1)).toString().trim();
      // หน้าจอ IC-2300H จริง ช่อง Memory 1-9 ไม่มี 0 นำหน้า (1, 2, ... 9, 10, 11)
      const displayCh = /^\d+$/.test(rawCh) ? String(parseInt(rawCh, 10)) : rawCh;

      // Update Power Display before T-SQL
      const cTagPwr = document.getElementById("c-tag-power");
      if (cTagPwr) {
        const pwr = (item.power || "HIGH").toString().toUpperCase();
        cTagPwr.innerText = pwr;
        cTagPwr.classList.add("active");
      }

      // Update Classic View

      const cfLarge = document.getElementById("classic-freq-large");

      if (cfLarge) cfLarge.innerText = parsed.freq;

      const cfSmall = document.getElementById("classic-freq-small");

      if (cfSmall) cfSmall.innerText = parsed.hz;

      const cfCh = document.getElementById("classic-ch-num");

      if (cfCh) cfCh.innerHTML = `<span class="lcd-mem-badge">M</span><span style="display:inline-block; min-width:30px; text-align:right;">${displayCh}</span>`;



      // Update Scope View

      const mMhz = document.getElementById("main-mhz");

      if (mMhz) mMhz.innerText = parsed.mhz;

      const mKhz = document.getElementById("main-khz");

      if (mKhz) mKhz.innerText = parsed.khz;

      const mHz = document.getElementById("main-hz");

      if (mHz) mHz.innerText = parsed.hz;

      const sTag = document.getElementById("scope-mem-tag");

      if (sTag) sTag.innerText = `M ${displayCh}`;

      // ซิงค์เลขช่องไปยังเมนูตั้งค่าและอัปเดตป้ายสถานะ
      const quickSelect = document.getElementById("select-quick-active-ch");
      const calBadge = document.getElementById("ch-ocr-status-badge");
      if (quickSelect) quickSelect.value = displayCh;
      if (calBadge) {
        calBadge.innerText = `ล็อกช่อง CH ${displayCh} แล้ว`;
        calBadge.style.background = "#065f46";
        calBadge.style.color = "#34d399";
      }
    }



    function sendGatewayJson(payloadObj) {

      const jsonStr = JSON.stringify(payloadObj);

      if (ws && ws.readyState === WebSocket.OPEN) {

        try { ws.send(jsonStr); } catch (e) {}

      }

      if (window.NativeBridge && typeof window.NativeBridge.sendWsCommand === "function") {

        try { window.NativeBridge.sendWsCommand(jsonStr); } catch (e) {}

      }

    }



    let cachedCamBaseUrl = "";

    let camFallbackIdx = 0;



    function getConfiguredStationHttpBaseUrl() {

      // 1. หากเปิดหน้าเว็บโดยตรงจาก IP กล่อง ESP32-S3 บนเบราว์เซอร์ (เช่น http://192.168.1.245 หรือ http://192.168.1.73)

      // ให้ใช้ IP ที่เปิดอยู่ในแถบ URL ทันทีเพื่อป้องกันปัญหา IP ไม่ตรงกัน

      if (window.location && window.location.protocol && window.location.protocol.startsWith("http")) {

        const hn = window.location.hostname || "";

        if (hn && hn !== "localhost" && hn !== "127.0.0.1" && window.location.port !== "8888") {

          return window.location.origin;

        }

      }



      // 2. กรณีใช้งานผ่านแอปพลิเคชัน Android (file:///android_asset/) ให้ดึง IP จากช่องตั้งค่า Server ปัจจุบัน (ค่าเริ่มต้น 192.168.1.245)

      const hostInput = document.getElementById("input-ddns-host");

      const portInput = document.getElementById("input-ddns-port");

      const settingsOpen = document.getElementById("settings-modal") && document.getElementById("settings-modal").classList.contains("open");

      const activeProf = (typeof getActiveProfile === "function") ? getActiveProfile() : null;



      let rawHost = "";

      let rawPort = "80";

      if (settingsOpen && hostInput && hostInput.value.trim()) {

        rawHost = hostInput.value.trim();

        rawPort = (portInput && portInput.value.trim()) ? portInput.value.trim() : "80";

      } else {

        rawHost = (activeProf && activeProf.host) || localStorage.getItem("kclink_ddns_host") || localStorage.getItem("kclink_box_ip") || "192.168.1.245";

        rawPort = (activeProf && activeProf.port) || localStorage.getItem("kclink_ddns_port") || "80";

      }



      let cleanHost = rawHost.replace(/^https?:\/\//i, "").replace(/^wss?:\/\//i, "").trim().split("/")[0];

      let port = (rawPort || "80").trim();

      if (cleanHost.includes(":")) {

        const parts = cleanHost.split(":");

        cleanHost = parts[0];

        if (parts[1]) port = parts[1];

      }

      if (!cleanHost) cleanHost = "192.168.1.245";

      return `http://${cleanHost}:${port}`;

    }



    function getStationHttpBaseUrl() {

      if (cachedCamBaseUrl) return cachedCamBaseUrl;

      return getConfiguredStationHttpBaseUrl();

    }



    function cycleNextCamFallbackBaseUrl() {
      cachedCamBaseUrl = getConfiguredStationHttpBaseUrl();
      return cachedCamBaseUrl;
    }



    let lastTuneStepTime = 0;
    const TUNE_DEBOUNCE_MS = 500; // หน่วงเวลา 0.5 วินาที เพื่อป้องกันการกดซ้ำถี่ๆ

    function sendTuneStep(dir) {
      const now = Date.now();
      if (now - lastTuneStepTime < TUNE_DEBOUNCE_MS) {
        return;
      }
      lastTuneStepTime = now;

      // ป้องกันการกดย้ำและแสดงสถานะกำลังประมวลผลเป็นเวลา 0.5 วินาที
      const tuneBtns = [
        document.getElementById('btn-tune-up-classic'),
        document.getElementById('btn-tune-dn-classic'),
        document.getElementById('btn-tune-up-scope'),
        document.getElementById('btn-tune-dn-scope')
      ].filter(Boolean);

      tuneBtns.forEach(b => {
        b.classList.add("tune-cooling");
      });

      const btnClassic = document.getElementById(dir === 'UP' ? 'btn-tune-up-classic' : 'btn-tune-dn-classic');

      const btnScope = document.getElementById(dir === 'UP' ? 'btn-tune-up-scope' : 'btn-tune-dn-scope');

      if (btnClassic) {

        btnClassic.classList.add("pulsing");

        setTimeout(() => btnClassic.classList.remove("pulsing"), 200);

      }

      if (btnScope) {

        btnScope.classList.add("pulsing");

        setTimeout(() => btnScope.classList.remove("pulsing"), 200);

      }

      setTimeout(() => {
        tuneBtns.forEach(b => {
          b.classList.remove("tune-cooling");
        });
      }, TUNE_DEBOUNCE_MS);



      if (dir === 'UP') memIdx = (memIdx + 1) % MEMORY_CHANNELS.length;
      else memIdx = (memIdx - 1 + MEMORY_CHANNELS.length) % MEMORY_CHANNELS.length;

      const activeItem = (Array.isArray(MEMORY_CHANNELS) && MEMORY_CHANNELS[memIdx]) ? MEMORY_CHANNELS[memIdx] : {};
      const itemCh = (activeItem.ch !== undefined ? activeItem.ch : (memIdx + 1)).toString().trim();
      const itemFreq = formatFrequencyString(activeItem.freq || "145.000");
      const itemPwr = (activeItem.power || "HIGH").toString().toUpperCase();

      updateFrequencyUI();

      try {
        localStorage.setItem("kclink_calibrated_ch", itemCh);
        localStorage.setItem("kclink_current_mem_ch", itemCh);
        localStorage.setItem("kclink_current_mem_idx", memIdx);
      } catch (e) {}


      // ส่งคำสั่งกดปุ่ม UP/DOWN และข้อมูลตำแหน่งช่องใหม่ไปยัง ESP32 ผ่าน WebSocket
      const isWsOpen = (ws && ws.readyState === WebSocket.OPEN) || (window.NativeBridge && typeof window.NativeBridge.sendWsCommand === "function");
      sendGatewayJson({
        type: "TUNE_STEP",
        dir: dir,
        idx: memIdx,
        ch: itemCh,
        freq: itemFreq,
        power: itemPwr,
        user: myCallsign || "Guest"
      });

      // หาก WebSocket ไม่ได้เชื่อมต่อ ให้สำรองส่งผ่าน HTTP API
      if (!isWsOpen) {
        const baseUrl = getStationHttpBaseUrl();
        fetch(`${baseUrl}/api/tune?dir=${encodeURIComponent(dir)}&idx=${memIdx}&ch=${encodeURIComponent(itemCh)}&freq=${encodeURIComponent(itemFreq)}&power=${encodeURIComponent(itemPwr)}&t=${Date.now()}`, { mode: "cors" }).catch(() => {});
      }
    }



    
    // ========================================================================
    // AUTO CAMERA CHANNEL RECOGNITION & BACKGROUND SYNC (7-SEGMENT OCR)
    // ========================================================================
    window.kclinkChRoi = {
      rx: 86,
      ry: 42,
      rw: 13,
      rh: 32
    };
    try {
      const savedChRoi = JSON.parse(localStorage.getItem("kclink_ch_roi") || "null");
      if (savedChRoi && typeof savedChRoi.rx === "number") {
        window.kclinkChRoi = Object.assign(window.kclinkChRoi, savedChRoi);
      }
    } catch (e) {}

    (function initLoadRoiFromEsp() {
      const baseUrl = getStationHttpBaseUrl();
      fetch(`${baseUrl}/api/roi?t=${Date.now()}`).then(r => r.json()).then(data => {
        if (!data) return;
        if (typeof data.x === 'number') {
          realCamRoi.x = data.x;
          realCamRoi.y = data.y;
          realCamRoi.w = data.w;
          realCamRoi.h = data.h;
          realCamRoi.locked = !!data.locked;
        }
        if (typeof data.ch_rx === 'number') {
          window.kclinkChRoi = {
            rx: data.ch_rx,
            ry: data.ch_ry,
            rw: data.ch_rw,
            rh: data.ch_rh
          };
          if (data.ch_val) {
            localStorage.setItem("kclink_calibrated_ch", data.ch_val);
          }
        }
      }).catch(() => {});
    })();

    function decode7SegFromBinArray(binArr, w, h) {
      if (w <= 6 || h <= 6) return null;

      function decodeDigit(xStartRel, xEndRel) {
        const dw = xEndRel - xStartRel;
        function getDensity(y0, y1, x0, x1) {
          const yStart = Math.floor(h * y0);
          const yEnd = Math.floor(h * y1);
          const xStart = Math.floor(w * (xStartRel + dw * x0));
          const xEnd = Math.floor(w * (xStartRel + dw * x1));
          let count = 0, total = 0;
          for (let y = yStart; y < yEnd; y++) {
            for (let x = xStart; x < xEnd; x++) {
              if (binArr[y * w + x] === 1) count++;
              total++;
            }
          }
          return total > 0 ? (count / total) : 0;
        }

        const dens = {
          A: getDensity(0.04, 0.22, 0.20, 0.80),
          B: getDensity(0.15, 0.48, 0.60, 0.98),
          C: getDensity(0.52, 0.85, 0.60, 0.98),
          D: getDensity(0.78, 0.96, 0.20, 0.80),
          E: getDensity(0.52, 0.85, 0.02, 0.40),
          F: getDensity(0.15, 0.48, 0.02, 0.40),
          G: getDensity(0.38, 0.62, 0.20, 0.80)
        };

        const vals = Object.values(dens);
        const maxV = Math.max(...vals);
        const minV = Math.min(...vals);

        // ตรวจสอบว่าไม่มีตัวเลข (ช่องว่าง) หรือ noise ที่ไม่มีคอนทราสต์ชัดเจน
        if (maxV < 0.20 || (maxV - minV) < 0.12) {
          return { digit: null, blank: true, minDiff: 0 };
        }

        const act = {};
        for (const k of ['A','B','C','D','E','F','G']) {
          act[k] = (dens[k] >= 0.35) ? 1 : 0;
        }

        const ideals = [
          { A:1, B:1, C:1, D:1, E:1, F:1, G:0 }, // 0
          { A:0, B:1, C:1, D:0, E:0, F:0, G:0 }, // 1
          { A:1, B:1, C:0, D:1, E:1, F:0, G:1 }, // 2
          { A:1, B:1, C:1, D:1, E:0, F:0, G:1 }, // 3
          { A:0, B:1, C:1, D:0, E:0, F:1, G:1 }, // 4
          { A:1, B:0, C:1, D:1, E:0, F:1, G:1 }, // 5
          { A:1, B:0, C:1, D:1, E:1, F:1, G:1 }, // 6
          { A:1, B:1, C:1, D:0, E:0, F:0, G:0 }, // 7
          { A:1, B:1, C:1, D:1, E:1, F:1, G:1 }, // 8
          { A:1, B:1, C:1, D:1, E:0, F:1, G:1 }  // 9
        ];

        let bestD = 0, minDiff = 99;
        for (let d = 0; d <= 9; d++) {
          let diff = 0;
          const id = ideals[d];
          for (const k of ['A','B','C','D','E','F','G']) {
            if (id[k] !== act[k]) diff++;
          }
          if (diff < minDiff) {
            minDiff = diff;
            bestD = d;
          }
        }
        // ตัวเลขจริงต้องตรงกับ pattern โดยมี segment ผิดพลาดได้ไม่เกิน 1 segment
        if (minDiff > 1) {
          return { digit: null, blank: true, minDiff: minDiff };
        }
        return { digit: bestD, blank: false, minDiff: minDiff };
      }

      const d1 = decodeDigit(0.0, 0.50);
      const d2 = decodeDigit(0.50, 1.0);

      if (d1.blank && d2.blank) return null;

      let numStr = "";
      let totalDiff = 0;
      if (!d1.blank && d1.digit !== null) {
        numStr += d1.digit;
        totalDiff += d1.minDiff;
      }
      if (!d2.blank && d2.digit !== null) {
        numStr += d2.digit;
        totalDiff += d2.minDiff;
      }

      const num = parseInt(numStr, 10);
      const conf = 14 - totalDiff;
      return { num, numStr, conf, d1, d2 };
    }

        window.lastDetectedChCandidate = null;

    async function testDetectCurrentChannelFromCamera() {
      // พักการสแกนสดชั่วคราว เพื่อไม่ให้ผลการสแกนสดมาทับหน้าจอขณะตรวจสอบ
      if (typeof setMemoryChRealtimeActive === "function") {
        setMemoryChRealtimeActive(false);
      }
      const inputEl = document.getElementById("input-current-active-ch");
      const detBox = document.getElementById("box-detected-ch");
      const feedbackEl = document.getElementById("ch-ocr-feedback");
      const btnTest = document.getElementById("btn-test-ch-ocr");

      const rawVal = (inputEl ? inputEl.value : "").trim();
      if (!rawVal) {
        if (feedbackEl) feedbackEl.innerHTML = '<span style="color:#f87171;">⚠️ กรุณากรอกเลขช่องที่หน้าจอวิทยุแสดงอยู่ก่อนกดตรวจสอบ</span>';
        if (inputEl) inputEl.focus();
        return;
      }
      const targetNum = parseInt(rawVal, 10);
      if (isNaN(targetNum)) {
        if (feedbackEl) feedbackEl.innerHTML = '<span style="color:#f87171;">⚠️ เลขช่องไม่ถูกต้อง</span>';
        return;
      }

      if (btnTest) btnTest.disabled = true;
      if (detBox) {
        detBox.innerText = "..";
        detBox.style.borderColor = "#f59e0b";
        detBox.style.color = "#f59e0b";
      }
      if (feedbackEl) feedbackEl.innerHTML = `<span style="color:#38bdf8;">⏳ กำลังจับภาพและตรวจสอบตัวเลขบนจอวิทยุ...</span>`;

      try {
        const baseUrl = getStationHttpBaseUrl();
        const img = new Image();
        img.crossOrigin = "anonymous";
        const imgLoaded = new Promise((resolve, reject) => {
          img.onload = () => resolve(img);
          img.onerror = () => reject(new Error("โหลดภาพจากกล้องไม่สำเร็จ"));
          setTimeout(() => reject(new Error("หมดเวลารอภาพจากกล้อง")), 4000);
        });
        img.src = `${baseUrl}/capture?t=${Date.now()}`;
        await imgLoaded;

        const roi = (typeof realCamRoi !== "undefined" && realCamRoi.w > 0) ? realCamRoi : { x: 17, y: 24, w: 66, h: 31 };
        const iw = img.naturalWidth || img.width;
        const ih = img.naturalHeight || img.height;

        const roiPxW = Math.round((roi.w / 100) * iw);
        const roiPxH = Math.round((roi.h / 100) * ih);

        const cvs = document.createElement("canvas");
        cvs.width = roiPxW;
        cvs.height = roiPxH;
        const ctx = cvs.getContext("2d", { willReadFrequently: true });
        drawCroppedRoiToCanvas(img, cvs);

        const imgData = ctx.getImageData(0, 0, roiPxW, roiPxH);
        const data = imgData.data;
        const grayArr = new Uint8Array(roiPxW * roiPxH);
        for (let i = 0, p = 0; i < data.length; i += 4, p++) {
          grayArr[p] = Math.round(0.299 * data[i] + 0.587 * data[i+1] + 0.114 * data[i+2]);
        }

        let exactCandidate = null;
        let exactConf = -999;
        let bestAnyCandidate = null;
        let bestAnyConf = -999;

        const directDec = (typeof decodeRadioMemoryChannelFromRoi === "function") ? decodeRadioMemoryChannelFromRoi(ctx, roiPxW, roiPxH) : null;
        if (directDec && directDec.chStr) {
          const directNum = directDec.num;
          if (directNum === targetNum || directDec.chStr === rawVal) {
            exactCandidate = { rx: 89, ry: 42, rw: 9, rh: 29, dec: { num: directNum, numStr: directDec.chStr, conf: 14 } };
          } else if (!bestAnyCandidate) {
            bestAnyCandidate = { rx: 89, ry: 42, rw: 9, rh: 29, dec: { num: directNum, numStr: directDec.chStr, conf: 12 } };
          }
        }

        // สแกน candidate windows ในแถบตัวเลข Memory
        for (let rx = 0.81; rx <= 0.89; rx += 0.01) {
          for (let ry = 0.38; ry <= 0.48; ry += 0.02) {
            for (const rwc of [0.12, 0.13, 0.14]) {
              for (const rhc of [0.28, 0.30, 0.32]) {
                const bx = Math.round(rx * roiPxW);
                const by = Math.round(ry * roiPxH);
                const bw = Math.round(rwc * roiPxW);
                const bh = Math.round(rhc * roiPxH);

                if (bx + bw > roiPxW || by + bh > roiPxH) continue;

                let cSum = 0, cMin = 255;
                const cropBin = new Uint8Array(bw * bh);
                const cropGray = new Uint8Array(bw * bh);
                for (let cy = 0; cy < bh; cy++) {
                  for (let cx = 0; cx < bw; cx++) {
                    const g = grayArr[(by + cy) * roiPxW + (bx + cx)];
                    cropGray[cy * bw + cx] = g;
                    cSum += g;
                    if (g < cMin) cMin = g;
                  }
                }
                const cMean = cSum / (bw * bh);
                const cThresh = (cMean + cMin) / 2;
                for (let k = 0; k < cropBin.length; k++) {
                  cropBin[k] = cropGray[k] < cThresh ? 1 : 0;
                }

                const dec = decode7SegFromBinArray(cropBin, bw, bh);
                if (dec && dec.num !== null && !isNaN(dec.num)) {
                  const candObj = { rx: Math.round(rx * 100), ry: Math.round(ry * 100), rw: Math.round(rwc * 100), rh: Math.round(rhc * 100), dec };
                  if (dec.conf > bestAnyConf) {
                    bestAnyConf = dec.conf;
                    bestAnyCandidate = candObj;
                  }
                  if (dec.num === targetNum || dec.numStr === rawVal) {
                    if (dec.conf > exactConf) {
                      exactConf = dec.conf;
                      exactCandidate = candObj;
                    }
                  }
                }
              }
            }
          }
        }

        if (exactCandidate) {
          window.lastDetectedChCandidate = exactCandidate;
          window.kclinkChRoi = {
            rx: exactCandidate.rx,
            ry: exactCandidate.ry,
            rw: exactCandidate.rw,
            rh: exactCandidate.rh
          };
          const displayNum = rawVal.startsWith('0') ? exactCandidate.dec.numStr.padStart(2, '0') : exactCandidate.dec.numStr;
          if (detBox) {
            detBox.innerText = displayNum;
            detBox.style.borderColor = "#10b981";
            detBox.style.color = "#34d399";
          }
          if (feedbackEl) {
            feedbackEl.innerHTML = `<span style="color:#34d399; font-weight:700;">✅ ตรวจพบเลขช่อง ${displayNum} ตรงกับที่กรอก! กดปุ่ม "บันทึกช่อง" เพื่อบันทึกตำแหน่ง</span>`;
          }
        } else if (bestAnyCandidate) {
          window.lastDetectedChCandidate = bestAnyCandidate;
          const detectedStr = rawVal.startsWith('0') ? bestAnyCandidate.dec.numStr.padStart(2, '0') : bestAnyCandidate.dec.numStr;
          if (detBox) {
            detBox.innerText = detectedStr;
            detBox.style.borderColor = "#f59e0b";
            detBox.style.color = "#f59e0b";
          }
          if (feedbackEl) {
            feedbackEl.innerHTML = `<span style="color:#f59e0b;">⚠️ กล้องตรวจพบเลข '<b>${detectedStr}</b>' (ไม่ตรงกับ '<b>${rawVal}</b>' ที่กรอก) - หากวิทยุเปิดช่องนี้อยู่จริง ให้ตรวจสอบความชัดหรือปรับกรอบสีเขียว</span>`;
          }
        } else {
          window.lastDetectedChCandidate = null;
          if (detBox) {
            detBox.innerText = "--";
            detBox.style.borderColor = "#ef4444";
            detBox.style.color = "#ef4444";
          }
          if (feedbackEl) {
            feedbackEl.innerHTML = `<span style="color:#ef4444;">❌ ไม่สามารถอ่านตัวเลขจากหน้าจอได้ กรุณาตรวจสอบความคมชัดของภาพกล้อง</span>`;
          }
        }
      } catch (err) {
        console.error("[CAM-OCR] Test error:", err);
        if (detBox) detBox.innerText = "ERR";
        if (feedbackEl) feedbackEl.innerHTML = `<span style="color:#f87171;">❌ เกิดข้อผิดพลาด: ${err.message}</span>`;
      } finally {
        if (btnTest) btnTest.disabled = false;
      }
    }



    function onSelectQuickActiveCh(val) {
      if (!val) return;
      const inputEl = document.getElementById("input-current-active-ch");
      if (inputEl) inputEl.value = val;
    }

    async function saveCurrentChannelPosition() {
      const quickSelect = document.getElementById("select-quick-active-ch");
      const feedbackEl = document.getElementById("ch-ocr-feedback");
      const badgeEl = document.getElementById("ch-ocr-status-badge");

      const rawVal = (quickSelect ? quickSelect.value : "").trim();
      if (!rawVal) {
        if (feedbackEl) feedbackEl.innerHTML = '<span style="color:#f87171;">⚠️ กรุณาเลือกช่องจากรายการก่อนบันทึก</span>';
        if (quickSelect) quickSelect.focus();
        return;
      }

      const targetNum = parseInt(rawVal, 10);
      if (isNaN(targetNum)) {
        if (feedbackEl) feedbackEl.innerHTML = '<span style="color:#f87171;">⚠️ เลขช่องไม่ถูกต้อง</span>';
        return;
      }

      // ค้นหาใน MEMORY_CHANNELS
      let matchedIdx = -1;
      let matchedChannel = null;
      const normTarget = rawVal.replace(/^0+/, "") || "0";

      if (Array.isArray(MEMORY_CHANNELS) && MEMORY_CHANNELS.length > 0) {
        for (let i = 0; i < MEMORY_CHANNELS.length; i++) {
          const itemCh = (MEMORY_CHANNELS[i].ch !== undefined ? MEMORY_CHANNELS[i].ch : (i + 1)).toString().trim();
          const normItem = itemCh.replace(/^0+/, "") || "0";
          if (itemCh === rawVal || normItem === normTarget || parseInt(itemCh, 10) === targetNum) {
            matchedIdx = i;
            matchedChannel = MEMORY_CHANNELS[i];
            break;
          }
        }
      }

      if (matchedIdx !== -1) {
        memIdx = matchedIdx;
        updateFrequencyUI();
        highlightMemoryRow(matchedIdx);
      }

      const chFreq = matchedChannel ? formatFrequencyString(matchedChannel.freq || "145.000") : "145.000";
      const chPower = matchedChannel ? (matchedChannel.power || "HIGH").toString().toUpperCase() : "HIGH";

      // บันทึกลง Storage
      try {
        localStorage.setItem("kclink_calibrated_ch", rawVal);
        localStorage.setItem("kclink_current_mem_ch", rawVal);
        localStorage.setItem("kclink_current_mem_idx", memIdx);
      } catch (e) {}

      // ส่งคำสั่งบันทึกไปยัง ESP32 ผ่านทั้ง WebSocket และ HTTP POST
      sendGatewayJson({
        type: "SET_ACTIVE_CHANNEL",
        idx: memIdx,
        ch: rawVal,
        freq: chFreq,
        power: chPower,
        user: myCallsign || "Guest"
      });

      try {
        const baseUrl = getStationHttpBaseUrl();
        const params = new URLSearchParams();
        params.append("idx", memIdx);
        params.append("ch", rawVal);
        params.append("freq", chFreq);
        params.append("power", chPower);
        fetch(`${baseUrl}/api/memory_channels/active`, {
          method: "POST",
          headers: { "Content-Type": "application/x-www-form-urlencoded" },
          body: params.toString()
        }).catch(() => {});
      } catch (e) {}

      if (badgeEl) {
        badgeEl.innerText = `ล็อกช่อง CH ${rawVal} แล้ว`;
        badgeEl.style.background = "#065f46";
        badgeEl.style.color = "#34d399";
      }

      if (quickSelect) {
        quickSelect.value = rawVal;
      }

      if (matchedChannel) {
        if (feedbackEl) feedbackEl.innerHTML = `<span style="color:#34d399;">✅ บันทึกตำแหน่งช่องปัจจุบันลงใน ESP32 เรียบร้อย! หน้าจอแสดงช่อง CH <b>${rawVal}</b> (${chFreq} MHz / ${chPower})</span>`;
      } else {
        if (feedbackEl) feedbackEl.innerHTML = `<span style="color:#fbbf24;">✅ บันทึกตำแหน่งช่อง CH <b>${rawVal}</b> ลงใน ESP32 แล้ว</span>`;
      }
    }

    const saveCalibratedChannelFromCamera = saveCurrentChannelPosition;

    // ------------------------------------------------------------------------
    // MEMORY FILE IMPORT (M.txt) & EXPORT
    // ------------------------------------------------------------------------
    function handleMemoryFileImport(event) {
      const file = event.target.files && event.target.files[0];
      if (!file) return;
      const reader = new FileReader();
      reader.onload = function(e) {
        const text = e.target.result;
        importMemoryChannelsFromText(text);
        event.target.value = "";
      };
      reader.readAsText(file, "UTF-8");
    }

    function importMemoryChannelsFromText(rawText) {
      if (!rawText || !rawText.trim()) {
        alert("ไฟล์ไม่มีข้อมูล");
        return;
      }
      const lines = rawText.split(/\r?\n/);
      const newChannels = [];

      for (let rawLine of lines) {
        let line = rawLine.trim();
        if (!line || line.startsWith("#") || line.startsWith("//")) continue;

        // ลบตัวเลขลำดับหน้า เช่น "1.", "2. ", "10) "
        line = line.replace(/^\d+[\.\)\-]\s*/, "").trim();

        // แยกด้วย comma, semicolon หรือ tab
        const parts = line.split(/[,;\t]+/).map(s => s.trim());
        if (parts.length >= 2) {
          const rawCh = parts[0];
          const rawFreq = parts[1];
          const rawPower = parts[2] ? parts[2].toUpperCase() : "HIGH";

          // สกัดเลขช่อง เช่น "CH 1", "CH1", "1" -> "1"
          const digitMatch = rawCh.match(/\d+/);
          const chStr = digitMatch ? String(parseInt(digitMatch[0], 10)) : String(newChannels.length + 1);

          // รูปแบบความถี่: แสดงตำแหน่งทศนิยมครบถ้วน (145.000, 153.200, 146.3375)
          const formattedFreq = formatFrequencyString(rawFreq);

          // กำลังส่ง (LOW, MID-LOW, MID, HIGH)
          let power = "HIGH";
          if (/MID[\s\-_]?LOW/i.test(rawPower)) power = "MID-LOW";
          else if (/LOW/i.test(rawPower)) power = "LOW";
          else if (/MID/i.test(rawPower)) power = "MID";
          else if (/HIGH/i.test(rawPower)) power = "HIGH";

          newChannels.push({
            ch: chStr,
            freq: formattedFreq,
            power: power
          });
        }
      }

      if (newChannels.length === 0) {
        alert("ไม่สามารถแยกข้อมูลช่องจากไฟล์ได้ กรุณาตรวจสอบรูปแบบ เช่น '1.CH 1,144.000,LOW'");
        return;
      }

      if (confirm(`พบข้อมูล ${newChannels.length} ช่องในไฟล์ ต้องการนำเข้าแทนที่รายการเดิมหรือไม่?`)) {
        MEMORY_CHANNELS = newChannels;
        memIdx = 0;
        saveMemoryChannelsToStorage(true);
        renderMemoryChannelsUI(true);
        updateFrequencyUI();
        alert(`✅ นำเข้าช่อง Memory เรียบร้อยทั้งหมด ${MEMORY_CHANNELS.length} ช่อง!`);
      }
    }

    function exportMemoryChannelsToFile() {
      if (!MEMORY_CHANNELS || MEMORY_CHANNELS.length === 0) {
        alert("ยังไม่มีรายการช่อง Memory ให้ส่งออก");
        return;
      }
      let content = "";
      MEMORY_CHANNELS.forEach((item, idx) => {
        const ch = item.ch || (idx + 1);
        const freq = formatFrequencyString(item.freq || "145.000");
        const pwr = item.power || "HIGH";
        content += `${idx + 1}.CH ${ch},${freq},${pwr}\r\n`;
      });
      const fileName = "memory.txt";
      if (window.NativeBridge && typeof window.NativeBridge.exportTextFile === "function") {
        window.NativeBridge.exportTextFile(fileName, content);
        return;
      }
      const blob = new Blob([content], { type: "text/plain;charset=utf-8" });
      const a = document.createElement("a");
      a.href = URL.createObjectURL(blob);
      a.download = fileName;
      a.click();
    }



    const calibrateCurrentChannelFromCamera = saveCalibratedChannelFromCamera;

    // ========================================================================
    // MEMORY CHANNEL REAL-TIME LIVE MONITOR (ACTIVE ONLY INSIDE MEMORY CH MENU)
    // ========================================================================
    let isMemoryChRealtimeActive = false;
    let memoryChRealtimeTimer = null;
    let isFetchingChRealtime = false;

    function setMemoryChRealtimeActive(active) {
      isMemoryChRealtimeActive = false;
      if (memoryChRealtimeTimer) {
        clearTimeout(memoryChRealtimeTimer);
        memoryChRealtimeTimer = null;
      }
      const ind = document.getElementById("ch-live-indicator");
      const txt = document.getElementById("ch-live-text");
      const detTxt = document.getElementById("ch-live-detected");

      if (!active) {
        isFetchingChRealtime = false;
        if (ind) ind.style.background = "#64748b";
        if (txt) txt.innerText = "พักการสแกนสด (ปิดเมนูแล้ว)";
        return;
      }

      if (ind) ind.style.background = "#10b981";
      if (txt) txt.innerText = "กำลังสแกนสดจากกล้อง (Real-time)";
      pollMemoryChRealtime();
    }

    async function pollMemoryChRealtime() {
      if (!isMemoryChRealtimeActive) return;

      const modal = document.getElementById("settings-modal");
      const grp = document.querySelector(".settings-blue-group.open #memory-channels-container");
      if (!modal || !modal.classList.contains("open") || !grp) {
        setMemoryChRealtimeActive(false);
        return;
      }

      if (isFetchingChRealtime) {
        memoryChRealtimeTimer = setTimeout(pollMemoryChRealtime, 650);
        return;
      }

      isFetchingChRealtime = true;
      try {
        const baseUrl = getStationHttpBaseUrl();
        const img = new Image();
        img.crossOrigin = "anonymous";
        const imgLoaded = new Promise((resolve, reject) => {
          img.onload = () => resolve(img);
          img.onerror = () => reject(new Error("fail"));
          setTimeout(() => reject(new Error("timeout")), 3000);
        });
        img.src = `${baseUrl}/capture?t=${Date.now()}`;
        await imgLoaded;

        if (!isMemoryChRealtimeActive) return;

        const roi = (typeof realCamRoi !== "undefined" && realCamRoi.w > 0) ? realCamRoi : { x: 17, y: 38, w: 77, h: 33 };
        const chRoi = window.kclinkChRoi || { rx: 86, ry: 42, rw: 13, rh: 32 };

        const iw = img.naturalWidth || img.width;
        const ih = img.naturalHeight || img.height;
        const roiPxX = Math.round((roi.x / 100) * iw);
        const roiPxY = Math.round((roi.y / 100) * ih);
        const roiPxW = Math.round((roi.w / 100) * iw);
        const roiPxH = Math.round((roi.h / 100) * ih);

        const cvs = document.createElement("canvas");
        cvs.width = roiPxW;
        cvs.height = roiPxH;
        const ctx = cvs.getContext("2d", { willReadFrequently: true });
        ctx.drawImage(img, roiPxX, roiPxY, roiPxW, roiPxH, 0, 0, roiPxW, roiPxH);

                const directPollDec = (typeof decodeRadioMemoryChannelFromRoi === "function") ? decodeRadioMemoryChannelFromRoi(ctx, roiPxW, roiPxH) : null;
        let dec = (directPollDec && directPollDec.chStr) ? { num: directPollDec.num, numStr: directPollDec.chStr } : null;

        const bx = Math.round((chRoi.rx / 100) * roiPxW);
        const by = Math.round((chRoi.ry / 100) * roiPxH);
        const bw = Math.round((chRoi.rw / 100) * roiPxW);
        const bh = Math.round((chRoi.rh / 100) * roiPxH);

        if (!dec && bw > 6 && bh > 6 && bx + bw <= roiPxW && by + bh <= roiPxH) {
          const cropData = ctx.getImageData(bx, by, bw, bh).data;
          let cSum = 0, cMin = 255;
          const cropBin = new Uint8Array(bw * bh);
          const cropGray = new Uint8Array(bw * bh);
          for (let i = 0, p = 0; i < cropData.length; i += 4, p++) {
            const g = Math.round(0.299 * cropData[i] + 0.587 * cropData[i+1] + 0.114 * cropData[i+2]);
            cropGray[p] = g;
            cSum += g;
            if (g < cMin) cMin = g;
          }
          const cMean = cSum / (bw * bh);
          const cThresh = (cMean + cMin) / 2;
          for (let k = 0; k < cropBin.length; k++) {
            cropBin[k] = cropGray[k] < cThresh ? 1 : 0;
          }
          dec = decode7SegFromBinArray(cropBin, bw, bh);
        }

        if (dec && dec.num !== null && !isNaN(dec.num)) {
            const detBox = document.getElementById("box-detected-ch");
            const detTxt = document.getElementById("ch-live-detected");
            const ind = document.getElementById("ch-live-indicator");
            const rawInput = (document.getElementById("input-current-active-ch")?.value || "").trim();
            const displayVal = rawInput.startsWith("0") ? dec.numStr.padStart(2, "0") : dec.numStr;

            if (detBox) {
              detBox.innerText = displayVal;
              if (rawInput && (dec.numStr === rawInput || parseInt(dec.numStr, 10) === parseInt(rawInput, 10))) {
                detBox.style.borderColor = "#10b981";
                detBox.style.color = "#34d399";
              } else {
                detBox.style.borderColor = "#f59e0b";
                detBox.style.color = "#f59e0b";
              }
            }
            if (detTxt) {
              detTxt.innerText = `ช่องจริง: CH ${displayVal}`;
            }
            if (ind) {
              ind.style.background = "#10b981";
            }

            // แสดงผลการตรวจจับเพื่อการปรับมุมกล้องเท่านั้น (ไม่เปลี่ยนตำแหน่งช่องระบบหลัก)
            console.log(`[REALTIME-CH] Detected CH ${dec.numStr} (view-only)`);
          }
      } catch (e) {
      } finally {
        isFetchingChRealtime = false;
        if (isMemoryChRealtimeActive) {
          memoryChRealtimeTimer = setTimeout(pollMemoryChRealtime, 650);
        }
      }
    }



    function syncChannelFromCameraBackground() {
      // Replaced by Centralized Memory Channel Tracker
    }

    // ---// ------------------------------------------------------------------------

    // ON-DEMAND REAL CAMERA SCREEN VIEW & SETTINGS ROI CALIBRATION ENGINE

    // ------------------------------------------------------------------------

    let isRealScreenActive = false;

    let isSettingsCamStreaming = false;

    let isRealCamFlipped = localStorage.getItem("kclink_real_cam_flip_v2") === "true";

    let realCamPollTimer = null;

    let settingsCamPollTimer = null;
    let isFetchingRealCam = false;
    let realCamFailCount = 0;
    let isFetchingSettingsCam = false;
    let settingsCamFailCount = 0;

    let realCamCountdownTimer = null;

    let realCamRemainingSec = 30;

    const REAL_CAM_AUTO_OFF_SECONDS = 30;



    let realCamRoi = {

      x: 8,

      y: 26,

      w: 72,

      h: 32,

      thresh: 128,

      locked: true

    };

    try {

      const savedRoi = JSON.parse(localStorage.getItem("kclink_real_cam_roi") || "null");

      if (savedRoi && typeof savedRoi.x === "number") {

        realCamRoi = Object.assign(realCamRoi, savedRoi);

      }

    } catch (e) {}



    let ddnsPollTimer = null;
    let ddnsProfilesCache = {
      provider: "noip",
      noip: { host: "", user: "", pass: "", enabled: false, status: "-", last_ip: "-" },
      duckdns: { host: "", token: "", enabled: false, status: "-", last_ip: "-" }
    };

    function renderDdnsProfileFields(fillForm = true) {
      const provEl = document.getElementById("ddns-provider");
      const hostEl = document.getElementById("ddns-host");
      const userEl = document.getElementById("ddns-user");
      const passEl = document.getElementById("ddns-pass");
      const enEl = document.getElementById("ddns-enabled");
      const st = document.getElementById("ddns-status");
      const ip = document.getElementById("ddns-last-ip");
      if (!provEl) return;
      const prov = provEl.value === "duckdns" ? "duckdns" : "noip";
      const p = ddnsProfilesCache[prov] || {};

      if (prov === "duckdns") {
        if (hostEl) hostEl.placeholder = "Domain เช่น xxxx.duckdns.org";
        if (userEl) userEl.placeholder = "DuckDNS Token (จากหน้าเว็บ duckdns.org)";
        if (passEl) passEl.style.display = "none";
        if (fillForm) {
          if (hostEl) hostEl.value = p.host || "";
          if (userEl) userEl.value = p.token || "";
          if (enEl) enEl.checked = !!p.enabled;
        }
      } else {
        if (hostEl) hostEl.placeholder = "Hostname เช่น xxx.ddns.net";
        if (userEl) userEl.placeholder = "Username / DDNS Key";
        if (passEl) passEl.style.display = "block";
        if (fillForm) {
          if (hostEl) hostEl.value = p.host || "";
          if (userEl) userEl.value = p.user || "";
          if (passEl) passEl.value = p.pass || "";
          if (enEl) enEl.checked = !!p.enabled;
        }
      }
      if (st) st.innerText = p.status || "-";
      if (ip) ip.innerText = p.last_ip || "-";
    }

    function onDdnsProviderChange() {
      renderDdnsProfileFields(true);
    }

    async function loadDdnsFromStation(fillForm = true, customBaseUrl = null) {
      const st = document.getElementById("ddns-status");
      try {
        const baseUrl = customBaseUrl || getConfiguredStationHttpBaseUrl();
        const res = await fetch(`${baseUrl}/api/ddns?t=${Date.now()}`, { mode: "cors" });
        const d = await res.json();
        ddnsProfilesCache.provider = d.provider === "duckdns" ? "duckdns" : "noip";
        if (d.noip) ddnsProfilesCache.noip = d.noip;
        if (d.duckdns) ddnsProfilesCache.duckdns = d.duckdns;
        const provEl = document.getElementById("ddns-provider");
        if (fillForm && provEl) {
          provEl.value = ddnsProfilesCache.provider;
        }
        renderDdnsProfileFields(fillForm);
        return d;
      } catch (e) {
        if (st) st.innerText = "เชื่อมต่อกล่องไม่ได้";
        return null;
      }
    }

    async function saveDdnsToStation() {
      const st = document.getElementById("ddns-status");
      if (st) st.innerText = "กำลังบันทึก...";
      const provEl = document.getElementById("ddns-provider");
      const prov = provEl && provEl.value === "duckdns" ? "duckdns" : "noip";
      const hostVal = document.getElementById("ddns-host").value.trim();
      const userVal = document.getElementById("ddns-user").value.trim();
      const passVal = document.getElementById("ddns-pass").value;
      const enVal = document.getElementById("ddns-enabled").checked;

      if (prov === "duckdns") {
        ddnsProfilesCache.duckdns = { ...ddnsProfilesCache.duckdns, host: hostVal, token: userVal, enabled: enVal };
      } else {
        ddnsProfilesCache.noip = { ...ddnsProfilesCache.noip, host: hostVal, user: userVal, pass: passVal || ddnsProfilesCache.noip.pass, enabled: enVal };
      }

      const body = new URLSearchParams({
        provider: prov,
        host: hostVal,
        user: userVal,
        pass: passVal,
        enabled: enVal ? "1" : "0"
      });
      try {
        await fetch(`${getConfiguredStationHttpBaseUrl()}/api/ddns`, { method: "POST", mode: "cors", body });
      } catch (e) {
        if (st) st.innerText = "บันทึกไม่สำเร็จ: เชื่อมต่อกล่องไม่ได้";
        return;
      }
      if (ddnsPollTimer) clearInterval(ddnsPollTimer);
      let tries = 0;
      ddnsPollTimer = setInterval(async () => {
        tries++;
        const d = await loadDdnsFromStation(false);
        const cur = d && d[prov];
        if (tries >= 15 || (cur && cur.status && cur.status !== "waiting")) {
          clearInterval(ddnsPollTimer);
          ddnsPollTimer = null;
        }
      }, 2000);
    }



    function saveRealCamRoiToStation() {

      try {

        localStorage.setItem("kclink_real_cam_roi", JSON.stringify(realCamRoi));

      } catch (e) {}

      const baseUrl = getStationHttpBaseUrl();

      const qs = `x=${Math.round(realCamRoi.x)}&y=${Math.round(realCamRoi.y)}&w=${Math.round(realCamRoi.w)}&h=${Math.round(realCamRoi.h)}&locked=${realCamRoi.locked ? 1 : 0}`;

      fetch(`${baseUrl}/api/roi?${qs}`, { method: "POST", mode: "cors" }).catch(() => {});

    }



    async function syncRealCamRoiFromStation(customBaseUrl = null) {

      try {

        const baseUrl = customBaseUrl || getStationHttpBaseUrl();

        const res = await fetch(`${baseUrl}/api/roi?t=${Date.now()}`, { mode: "cors" });

        if (res.ok) {

          const data = await res.json();

          if (data && typeof data.w === "number" && data.w >= 10) {

            realCamRoi.x = data.x;

            realCamRoi.y = data.y;

            realCamRoi.w = data.w;

            realCamRoi.h = data.h;

            realCamRoi.locked = data.locked !== false;

            localStorage.setItem("kclink_real_cam_roi", JSON.stringify(realCamRoi));

            if (typeof syncSettingsCamRoiSliders === "function") syncSettingsCamRoiSliders();

          }

        }

      } catch (e) {}

    }

    async function syncAllCentralSettingsFromUrl(customBaseUrl = null) {
      const baseUrl = customBaseUrl || getStationHttpBaseUrl();
      if (!baseUrl) return;
      const tasks = [];
      if (typeof loadWifiStatusFromStation === "function") {
        tasks.push(Promise.resolve().then(() => loadWifiStatusFromStation(baseUrl)));
      }
      if (typeof loadDdnsFromStation === "function") {
        tasks.push(loadDdnsFromStation(true, baseUrl));
      }
      if (typeof syncMemoryChannelsFromStation === "function") {
        tasks.push(syncMemoryChannelsFromStation(true, baseUrl));
      }
      if (typeof syncRealCamRoiFromStation === "function") {
        tasks.push(syncRealCamRoiFromStation(baseUrl));
      }
      tasks.push(
        fetch(`${baseUrl}/api/status?t=${Date.now()}`, { mode: "cors" })
          .then(r => (r && r.ok ? r.json() : null))
          .then(data => {
            if (!data) return;
            if (typeof data.vox_thresh === "number") {
              localStorage.setItem("kclink_vox_threshold", String(data.vox_thresh));
              const selVox = document.getElementById("sel-vox-sens");
              if (selVox) {
                selVox.value = String(data.vox_thresh);
                const badge = document.getElementById("vox-sens-badge");
                if (badge && selVox.selectedIndex >= 0) {
                  badge.innerText = selVox.options[selVox.selectedIndex].text.split(" - ")[0];
                }
              }
            }
            if (typeof data.vox_hang === "number") {
              localStorage.setItem("kclink_vox_hang", String(data.vox_hang));
              const selHang = document.getElementById("sel-vox-hang");
              if (selHang) {
                selHang.value = String(data.vox_hang);
                const badgeHang = document.getElementById("vox-hang-badge");
                if (badgeHang && selHang.selectedIndex >= 0) {
                  badgeHang.innerText = selHang.options[selHang.selectedIndex].text.split(" - ")[0];
                }
              }
            }
            voxConfigDirty = false;
            memoryChannelsDirty = false;
          })
          .catch(() => {})
      );
      await Promise.allSettled(tasks);
    }



    function setStationCameraPower(powerOn) {

      sendGatewayJson({

        type: "CAM_POWER",

        on: !!powerOn,

        user: myCallsign || "ANDROID"

      });

      const baseUrl = getStationHttpBaseUrl();

      fetch(`${baseUrl}/api/cam/power?on=${powerOn ? 1 : 0}&t=${Date.now()}`, { mode: "cors" }).catch(() => {});

    }



    function resetRealScreenAutoOffTimer() {
      realCamRemainingSec = REAL_CAM_AUTO_OFF_SECONDS;
      const lbl = document.getElementById("real-screen-btn-label");
      if (lbl && isRealScreenActive) lbl.innerText = `ปิดหน้าจอ(${realCamRemainingSec})`;
      const badge = document.getElementById("real-cam-timer-badge");
      if (badge) badge.innerText = `⚡ ${realCamRemainingSec}s`;
    }



    function toggleRealScreen() {

      if (isRealScreenActive) {

        stopRealScreenMode("กลับสู่หน้าจอกราฟิก และสั่งพักการทำงานของกล้องแล้ว");

      } else {

        startRealScreenMode();

      }

    }



    function startRealScreenMode() {
      cachedCamBaseUrl = "";
      isRealScreenActive = true;
      lastLiveOcrCheckTime = 0;
      isFetchingRealCam = false;
      realCamFailCount = 0;



      // 1. สลับหน้าจอหลักเป็น #screen-real-cam (แสดงเฉพาะภาพในกรอบที่ตั้งค่าไว้ในเมนูตั้งค่า)

      const screenTheme1 = document.getElementById("screen-theme-1");

      const screenTheme2 = document.getElementById("screen-theme-2");

      const screenRealCam = document.getElementById("screen-real-cam");

      if (screenTheme1) screenTheme1.style.display = "none";

      if (screenTheme2) screenTheme2.style.display = "none";

      if (screenRealCam) screenRealCam.style.display = "block";

      stopScopeAnimation();



      // 2. เปลี่ยนสถานะปุ่ม "แสดงจอจริง" เป็นโหมดเปิดทำงาน

      const btn = document.getElementById("btn-real-screen-toggle");
      const lbl = document.getElementById("real-screen-btn-label");
      if (btn) btn.classList.add("active");
      realCamRemainingSec = REAL_CAM_AUTO_OFF_SECONDS;
      if (lbl) lbl.innerText = `ปิดหน้าจอ(${realCamRemainingSec})`;

      const overlay = document.getElementById("real-cam-loading-overlay");
      const loadTxt = document.getElementById("real-cam-loading-text");
      if (overlay) overlay.style.display = "flex";
      if (loadTxt) loadTxt.innerText = `กำลังดึงภาพหน้าจอจริงจาก ${getStationHttpBaseUrl()}...`;

      // 3. สั่งเปิดกล้องและซิงก์ตำแหน่งกรอบสีเขียวที่บันทึกไว้
      setStationCameraPower(true);
      syncRealCamRoiFromStation();

      // 4. เริ่มนับถอยหลัง 30 วินาที: ปิดหน้าจอ(30) -> (29) -> ... -> (1) -> ปิดหน้าจอกลับมาหน้าจอหลัก
      resetRealScreenAutoOffTimer();
      if (realCamCountdownTimer) clearInterval(realCamCountdownTimer);
      realCamCountdownTimer = setInterval(() => {
        if (!isRealScreenActive) return;
        realCamRemainingSec--;
        const curLbl = document.getElementById("real-screen-btn-label");
        const badge = document.getElementById("real-cam-timer-badge");
        if (realCamRemainingSec > 0) {
          if (curLbl) curLbl.innerText = `ปิดหน้าจอ(${realCamRemainingSec})`;
          if (badge) badge.innerText = `⚡ ${realCamRemainingSec}s`;
        } else {
          stopRealScreenMode("หมดเวลาแสดงหน้าจออัตโนมัติ 30 วินาที (ปิดกล้องเพื่อลดความร้อน)");
        }
      }, 1000);

      showToast("📷 เปิดแสดงหน้าจอแล้ว! (นับถอยหลัง 30 วินาที)", 3000);

      fetchNextRealScreenFrame();

    }



    function stopRealScreenMode(toastReason) {
      if (!isRealScreenActive) return;
      isRealScreenActive = false;
      isFetchingRealCam = false;



      if (realCamPollTimer) {

        clearTimeout(realCamPollTimer);

        realCamPollTimer = null;

      }

      if (realCamCountdownTimer) {

        clearInterval(realCamCountdownTimer);

        realCamCountdownTimer = null;

      }



      if (!isSettingsCamStreaming) {

        setStationCameraPower(false);

      }



      const btn = document.getElementById("btn-real-screen-toggle");

      const lbl = document.getElementById("real-screen-btn-label");

      if (btn) btn.classList.remove("active");

      if (lbl) lbl.innerText = "📷 แสดงหน้าจอ";



      applyTheme(currentTheme);
      updateFrequencyUI();



      if (toastReason) {

        showToast(`✓ ${toastReason}`, 3000);

      }

    }



    function drawCroppedRoiToCanvas(imgElem, targetCanvas) {

      if (!targetCanvas || !imgElem || !imgElem.naturalWidth || !imgElem.naturalHeight) return;

      const sCtx = targetCanvas.getContext("2d");



      const sx = Math.max(0, (realCamRoi.x / 100) * imgElem.naturalWidth);

      const sy = Math.max(0, (realCamRoi.y / 100) * imgElem.naturalHeight);

      const sw = Math.max(16, (realCamRoi.w / 100) * imgElem.naturalWidth);

      const sh = Math.max(16, (realCamRoi.h / 100) * imgElem.naturalHeight);



      const PW = targetCanvas.width;

      const PH = targetCanvas.height;



      sCtx.save();

      if (isRealCamFlipped) {

        sCtx.scale(-1, 1);

        sCtx.drawImage(imgElem, sx, sy, sw, sh, -PW, 0, PW, PH);

      } else {

        sCtx.drawImage(imgElem, sx, sy, sw, sh, 0, 0, PW, PH);

      }

      sCtx.restore();

    }



        
    function decodeRadioMemoryChannelFromRoi(ctx, roiPxW, roiPxH) {
      if (!ctx || roiPxW < 20 || roiPxH < 20) return null;

      // 1. Tens patch (cols 88.5% to 92.2%, rows 42% to 71%)
      const tx = Math.round(0.885 * roiPxW);
      const ty = Math.round(0.42 * roiPxH);
      const tw = Math.max(4, Math.round(0.037 * roiPxW));
      const th = Math.max(6, Math.round(0.29 * roiPxH));

      // 2. Units patch (cols 92.0% to 97.5%, rows 42% to 71%)
      const ux = Math.round(0.920 * roiPxW);
      const uy = Math.round(0.42 * roiPxH);
      const uw = Math.max(6, Math.round(0.055 * roiPxW));
      const uh = Math.max(6, Math.round(0.29 * roiPxH));

      // Check tens digit (specifically the stroke for '1')
      let hasTens1 = false;
      try {
        const tImgData = ctx.getImageData(tx, ty, tw, th).data;
        let tMin = 255, tSum = 0;
        const tGray = new Uint8Array(tw * th);
        for (let i = 0, p = 0; i < tImgData.length; i += 4, p++) {
          const g = Math.round(0.299 * tImgData[i] + 0.587 * tImgData[i+1] + 0.114 * tImgData[i+2]);
          tGray[p] = g;
          tSum += g;
          if (g < tMin) tMin = g;
        }
        const tMean = tSum / (tw * th);
        const tThresh = (tMean + tMin) / 2;
        const tColSums = new Int32Array(tw);
        let tBinTotal = 0;
        for (let y = 0; y < th; y++) {
          for (let x = 0; x < tw; x++) {
            if (tGray[y * tw + x] < tThresh) {
              tColSums[x]++;
              tBinTotal++;
            }
          }
        }
        let maxCol = 0;
        for (let x = 0; x < tw; x++) {
          if (tColSums[x] > maxCol) maxCol = tColSums[x];
        }
        hasTens1 = (maxCol >= th * 0.35) && (tBinTotal >= 18);
      } catch (e) {}

      // Decode units digit with unslanting and peak stroke presence
      let bestUnit = null;
      try {
        const uImgData = ctx.getImageData(ux, uy, uw, uh).data;
        let uMin = 255, uSum = 0;
        const uGray = new Uint8Array(uw * uh);
        for (let i = 0, p = 0; i < uImgData.length; i += 4, p++) {
          const g = Math.round(0.299 * uImgData[i] + 0.587 * uImgData[i+1] + 0.114 * uImgData[i+2]);
          uGray[p] = g;
          uSum += g;
          if (g < uMin) uMin = g;
        }
        const uMean = uSum / (uw * uh);
        const uThresh = (uMean + uMin) / 2;
        const uBin = new Uint8Array(uw * uh);
        for (let k = 0; k < uBin.length; k++) {
          uBin[k] = uGray[k] < uThresh ? 1 : 0;
        }

        // Unslant rows by shifting to left
        const unslanted = new Uint8Array(uw * uh);
        for (let y = 0; y < uh; y++) {
          const shift = Math.floor((uh - y) * 0.18);
          for (let x = 0; x < uw; x++) {
            const srcX = x + shift - 2;
            if (srcX >= 0 && srcX < uw) {
              unslanted[y * uw + x] = uBin[y * uw + srcX];
            }
          }
        }

        function segActiveH(y0, y1, x0, x1) {
          const ys = Math.floor(uh * y0);
          const ye = Math.floor(uh * y1);
          const xs = Math.floor(uw * x0);
          const xe = Math.floor(uw * x1);
          const wSub = xe - xs;
          if (wSub <= 0 || ye <= ys) return 0;
          let maxRowDensity = 0;
          for (let y = ys; y < ye; y++) {
            let rowCnt = 0;
            for (let x = xs; x < xe; x++) {
              if (unslanted[y * uw + x] === 1) rowCnt++;
            }
            const rDens = rowCnt / wSub;
            if (rDens > maxRowDensity) maxRowDensity = rDens;
          }
          return maxRowDensity;
        }

        function segActiveV(y0, y1, x0, x1) {
          const ys = Math.floor(uh * y0);
          const ye = Math.floor(uh * y1);
          const xs = Math.floor(uw * x0);
          const xe = Math.floor(uw * x1);
          const hSub = ye - ys;
          if (hSub <= 0 || xe <= xs) return 0;
          let maxColDensity = 0;
          for (let x = xs; x < xe; x++) {
            let colCnt = 0;
            for (let y = ys; y < ye; y++) {
              if (unslanted[y * uw + x] === 1) colCnt++;
            }
            const cDens = colCnt / hSub;
            if (cDens > maxColDensity) maxColDensity = cDens;
          }
          return maxColDensity;
        }

        const segs = {
          A: segActiveH(0.08, 0.22, 0.20, 0.80),
          B: segActiveV(0.20, 0.48, 0.60, 0.95),
          C: segActiveV(0.55, 0.85, 0.60, 0.95),
          D: segActiveH(0.82, 0.96, 0.20, 0.80),
          E: segActiveV(0.55, 0.85, 0.05, 0.40),
          F: segActiveV(0.20, 0.48, 0.05, 0.40),
          G: segActiveH(0.44, 0.58, 0.20, 0.80)
        };

        const ideals = [
          { A:1, B:1, C:1, D:1, E:1, F:1, G:0 }, // 0
          { A:0, B:1, C:1, D:0, E:0, F:0, G:0 }, // 1
          { A:1, B:1, C:0, D:1, E:1, F:0, G:1 }, // 2
          { A:1, B:1, C:1, D:1, E:0, F:0, G:1 }, // 3
          { A:0, B:1, C:1, D:0, E:0, F:1, G:1 }, // 4
          { A:1, B:0, C:1, D:1, E:0, F:1, G:1 }, // 5
          { A:1, B:0, C:1, D:1, E:1, F:1, G:1 }, // 6
          { A:1, B:1, C:1, D:0, E:0, F:0, G:0 }, // 7
          { A:1, B:1, C:1, D:1, E:1, F:1, G:1 }, // 8
          { A:1, B:1, C:1, D:1, E:0, F:1, G:1 }  // 9
        ];

        const act = {};
        for (const k of ['A','B','C','D','E','F','G']) {
          act[k] = segs[k] >= 0.35 ? 1 : 0;
        }

        let minDiff = 99;
        for (let d = 0; d <= 9; d++) {
          let diff = 0;
          const id = ideals[d];
          for (const k of ['A','B','C','D','E','F','G']) {
            if (act[k] !== id[k]) diff++;
          }
          if (diff < minDiff) {
            minDiff = diff;
            bestUnit = d;
          }
        }
      } catch (e) {}

      if (bestUnit === null) return null;
      const detectedCh = (hasTens1 ? "1" : "") + bestUnit.toString();
      return { chStr: detectedCh, num: parseInt(detectedCh, 10), hasTens1, bestUnit };
    }

    function checkChOcrOnLiveFrame(img) {
      // Replaced by Centralized Memory Channel Tracker
    }

    function fetchNextRealScreenFrame() {
      if (!isRealScreenActive || isFetchingRealCam) return;
      isFetchingRealCam = true;
      const baseUrl = getStationHttpBaseUrl();
      const probeImg = new Image();

      probeImg.onload = function() {
        isFetchingRealCam = false;
        if (!isRealScreenActive) return;
        realCamFailCount = 0;
        cachedCamBaseUrl = baseUrl;
        const overlay = document.getElementById("real-cam-loading-overlay");
        if (overlay) overlay.style.display = "none";
        const statusLbl = document.getElementById("real-cam-status-label");
        if (statusLbl) statusLbl.innerText = "LIVE LCD";

        const screenCanvas = document.getElementById("real-screen-canvas");
        drawCroppedRoiToCanvas(probeImg, screenCanvas);
        if (typeof checkChOcrOnLiveFrame === "function") {
          checkChOcrOnLiveFrame(probeImg);
        }
        realCamPollTimer = setTimeout(fetchNextRealScreenFrame, 65);
      };

      probeImg.onerror = function() {
        isFetchingRealCam = false;
        if (!isRealScreenActive) return;
        realCamFailCount++;
        if (realCamFailCount >= 4) {
          const overlay = document.getElementById("real-cam-loading-overlay");
          if (overlay) overlay.style.display = "flex";
          const loadTxt = document.getElementById("real-cam-loading-text");
          if (loadTxt) loadTxt.innerText = `กำลังเชื่อมต่อกล้อง (${baseUrl})...`;
        }
        realCamPollTimer = setTimeout(fetchNextRealScreenFrame, 150);
      };

      probeImg.src = `${baseUrl}/capture?t=${Date.now()}`;
    }



    // ------------------------------------------------------------------------

    // เมนู "ตั้งค่าการแสดงผลหน้าจอจริง" ในหน้า Settings (ลากกรอบสีเขียว & Lock Position)

    // ------------------------------------------------------------------------

    function syncSettingsCamRoiSliders() {

      const rx = document.getElementById("rng-set-roix");

      const ry = document.getElementById("rng-set-roiy");

      const rw = document.getElementById("rng-set-roiw");

      const rh = document.getElementById("rng-set-roih");

      if (rx) rx.value = Math.round(realCamRoi.x);

      if (ry) ry.value = Math.round(realCamRoi.y);

      if (rw) rw.value = Math.round(realCamRoi.w);

      if (rh) rh.value = Math.round(realCamRoi.h);



      const lx = document.getElementById("lbl-set-roix");

      const ly = document.getElementById("lbl-set-roiy");

      const lw = document.getElementById("lbl-set-roiw");

      const lh = document.getElementById("lbl-set-roih");

      if (lx) lx.innerText = Math.round(realCamRoi.x) + "%";

      if (ly) ly.innerText = Math.round(realCamRoi.y) + "%";

      if (lw) lw.innerText = Math.round(realCamRoi.w) + "%";

      if (lh) lh.innerText = Math.round(realCamRoi.h) + "%";



      // อัปเดตสถานะปุ่ม Lock / Unlock

      const lockBtn = document.getElementById("btn-settings-lock-roi");

      const lockBadge = document.getElementById("settings-cam-lock-badge");

      if (lockBtn) {

        if (realCamRoi.locked) {

          lockBtn.style.background = "linear-gradient(135deg, #0284c7, #0369a1)";

          lockBtn.style.borderColor = "#38bdf8";

          lockBtn.innerText = "🔓 ปลดล็อกเพื่อขยับกรอบใหม่ (Unlock Position)";

        } else {

          lockBtn.style.background = "linear-gradient(135deg, #16a34a, #15803d)";

          lockBtn.style.borderColor = "#22c55e";

          lockBtn.innerText = "🔒 บันทึกและล็อกตำแหน่งกรอบ (Lock Position)";

        }

      }

      if (lockBadge) {

        if (realCamRoi.locked) {

          lockBadge.style.background = "rgba(22,163,74,0.25)";

          lockBadge.style.borderColor = "#22c55e";

          lockBadge.style.color = "#4ade80";

          lockBadge.innerText = "🔒 LOCKED";

        } else {

          lockBadge.style.background = "rgba(245,158,11,0.25)";

          lockBadge.style.borderColor = "#f59e0b";

          lockBadge.style.color = "#fbbf24";

          lockBadge.innerText = "🟢 กำลังปรับกรอบ";

        }

      }

    }



    function onSettingsRoiSliderChange() {

      if (realCamRoi.locked) {

        realCamRoi.locked = false;

      }

      const rx = document.getElementById("rng-set-roix");

      const ry = document.getElementById("rng-set-roiy");

      const rw = document.getElementById("rng-set-roiw");

      const rh = document.getElementById("rng-set-roih");

      if (rx) realCamRoi.x = parseInt(rx.value) || 0;

      if (ry) realCamRoi.y = parseInt(ry.value) || 0;

      if (rw) realCamRoi.w = Math.min(100 - realCamRoi.x, parseInt(rw.value) || 20);

      if (rh) realCamRoi.h = Math.min(100 - realCamRoi.y, parseInt(rh.value) || 20);

      syncSettingsCamRoiSliders();

      const rawImg = document.getElementById("settings-cam-raw-img");

      if (rawImg && rawImg.naturalWidth) {

        renderSettingsCalibrationFrame(rawImg);

      }

    }



    function toggleSettingsRoiLock() {

      realCamRoi.locked = !realCamRoi.locked;

      syncSettingsCamRoiSliders();

      saveRealCamRoiToStation();

      const rawImg = document.getElementById("settings-cam-raw-img");

      if (rawImg && rawImg.naturalWidth) {

        renderSettingsCalibrationFrame(rawImg);

      }

      if (realCamRoi.locked) {

        showToast("🔒 บันทึกและล็อกตำแหน่งกรอบหน้าจอจริงเรียบร้อยแล้ว!", 3000);

      } else {

        showToast("🟢 ปลดล็อกกรอบแล้ว สามารถลากกรอบสีเขียวหรือปรับสไลเดอร์ได้เลย", 3000);

      }

    }



    function toggleRealCamFlip() {

      isRealCamFlipped = !isRealCamFlipped;

      localStorage.setItem("kclink_real_cam_flip_v2", isRealCamFlipped ? "true" : "false");

      const rawImg = document.getElementById("settings-cam-raw-img");

      if (rawImg && rawImg.naturalWidth) {

        renderSettingsCalibrationFrame(rawImg);

      }

    }



    function toggleSettingsCamStream() {

      if (isSettingsCamStreaming) {

        stopSettingsCamStream();

      } else {

        startSettingsCamStream();

      }

    }



    function startSettingsCamStream() {
      isSettingsCamStreaming = true;
      isFetchingSettingsCam = false;
      settingsCamFailCount = 0;

      const btn = document.getElementById("btn-settings-cam-stream");

      if (btn) {

        btn.style.background = "linear-gradient(135deg, #dc2626, #b91c1c)";

        btn.style.borderColor = "#f87171";

        btn.innerHTML = "<span>📴 ปิดกล้องตั้งค่า</span>";

      }

      const ph = document.getElementById("settings-cam-placeholder");

      if (ph) {

        ph.style.display = "block";

        ph.innerHTML = `⏳ กำลังดึงภาพสดจากกล้องที่ <b>${getStationHttpBaseUrl()}</b>...`;

      }

      setStationCameraPower(true);

      syncSettingsCamRoiSliders();

      fetchNextSettingsCamFrame();

    }



    function stopSettingsCamStream() {
      if (!isSettingsCamStreaming) return;
      isSettingsCamStreaming = false;
      isFetchingSettingsCam = false;

      if (settingsCamPollTimer) {

        clearTimeout(settingsCamPollTimer);

        settingsCamPollTimer = null;

      }

      const btn = document.getElementById("btn-settings-cam-stream");

      if (btn) {

        btn.style.background = "linear-gradient(135deg, #059669, #047857)";

        btn.style.borderColor = "#10b981";

        btn.innerHTML = "<span>📷 เปิดกล้องเพื่อตั้งค่ากรอบหน้าจอ</span>";

      }

      if (!isRealScreenActive) {

        setStationCameraPower(false);

      }

    }



    function renderSettingsCalibrationFrame(imgElem) {

      const rawImg = document.getElementById("settings-cam-raw-img");

      const roiCanvas = document.getElementById("settings-cam-roi-canvas");

      const previewCanvas = document.getElementById("settings-cam-preview-canvas");



      if (previewCanvas) {

        drawCroppedRoiToCanvas(imgElem, previewCanvas);

      }



      if (rawImg && roiCanvas && rawImg.clientWidth > 0 && rawImg.clientHeight > 0) {

        if (roiCanvas.width !== rawImg.clientWidth || roiCanvas.height !== rawImg.clientHeight) {

          roiCanvas.width = rawImg.clientWidth;

          roiCanvas.height = rawImg.clientHeight;

        }

        const rCtx = roiCanvas.getContext("2d");

        const dw = roiCanvas.width;

        const dh = roiCanvas.height;

        rCtx.clearRect(0, 0, dw, dh);



        const rx = (realCamRoi.x / 100) * dw;

        const ry = (realCamRoi.y / 100) * dh;

        const rw = (realCamRoi.w / 100) * dw;

        const rh = (realCamRoi.h / 100) * dh;



        rCtx.strokeStyle = realCamRoi.locked ? "#22c55e" : "#fbbf24";

        rCtx.lineWidth = 3;

        rCtx.strokeRect(rx, ry, rw, rh);



        rCtx.fillStyle = realCamRoi.locked ? "rgba(22, 163, 74, 0.9)" : "rgba(245, 158, 11, 0.92)";

        rCtx.fillRect(rx, Math.max(0, ry - 20), Math.min(dw - rx, 240), 20);

        rCtx.fillStyle = realCamRoi.locked ? "#ffffff" : "#1c1917";

        rCtx.font = "bold 10.5px monospace";

        rCtx.fillText(

          realCamRoi.locked ? "🔒 LOCKED (กรอบที่ล็อกไว้)" : "🟢 ลากกรอบคลุมจอวิทยุ",

          rx + 6,

          Math.max(14, ry - 6)

        );

      }

    }



    function fetchNextSettingsCamFrame() {
      if (!isSettingsCamStreaming || isFetchingSettingsCam) return;
      isFetchingSettingsCam = true;
      const baseUrl = getStationHttpBaseUrl();
      const probeImg = new Image();

      probeImg.onload = function() {
        isFetchingSettingsCam = false;
        if (!isSettingsCamStreaming) return;
        settingsCamFailCount = 0;
        cachedCamBaseUrl = baseUrl;
        const ph = document.getElementById("settings-cam-placeholder");
        const rawImg = document.getElementById("settings-cam-raw-img");
        const roiCanvas = document.getElementById("settings-cam-roi-canvas");
        const resInfo = document.getElementById("settings-cam-res-info");

        if (ph) ph.style.display = "none";
        if (rawImg) {
          rawImg.style.display = "block";
          rawImg.src = probeImg.src;
        }
        if (roiCanvas) roiCanvas.style.display = "block";
        if (resInfo) resInfo.innerText = `${probeImg.naturalWidth}×${probeImg.naturalHeight} LIVE`;

        requestAnimationFrame(() => renderSettingsCalibrationFrame(probeImg));
        settingsCamPollTimer = setTimeout(fetchNextSettingsCamFrame, 65);
      };

      probeImg.onerror = function() {
        isFetchingSettingsCam = false;
        if (!isSettingsCamStreaming) return;
        settingsCamFailCount++;
        if (settingsCamFailCount >= 4) {
          const ph = document.getElementById("settings-cam-placeholder");
          if (ph) {
            ph.style.display = "block";
            ph.innerHTML = `⚠️ กำลังเชื่อมต่อกล้องที่ <b>${baseUrl}/capture</b>...<br><span style="font-size:10px; color:#fbbf24;">(กรุณาตรวจสอบว่าเสียบสายกล้องเข้าพอร์ต OTG และเปิดสวิตช์แล้ว)</span>`;
          }
        }
        settingsCamPollTimer = setTimeout(fetchNextSettingsCamFrame, 150);
      };

      probeImg.src = `${baseUrl}/capture?t=${Date.now()}`;
    }



    // ระบบลากกรอบสีเขียวในหน้าเมนู Settings ("ตั้งค่าการแสดงผลหน้าจอจริง")

    (function initSettingsCamRoiDrag() {

      window.addEventListener("DOMContentLoaded", () => {

        const roiCanvas = document.getElementById("settings-cam-roi-canvas");

        if (!roiCanvas) return;

        let dragging = false;

        let startX = 0, startY = 0;



        function getPctCoords(e) {

          const rect = roiCanvas.getBoundingClientRect();

          const clientX = (e.touches && e.touches.length) ? e.touches[0].clientX : e.clientX;

          const clientY = (e.touches && e.touches.length) ? e.touches[0].clientY : e.clientY;

          const px = Math.max(0, Math.min(100, ((clientX - rect.left) / Math.max(1, rect.width)) * 100));

          const py = Math.max(0, Math.min(100, ((clientY - rect.top) / Math.max(1, rect.height)) * 100));

          return { x: px, y: py };

        }



        function onDown(e) {

          if (realCamRoi.locked) {

            showToast("🔓 กรุณากดปุ่ม 'ปลดล็อกเพื่อขยับกรอบใหม่' ด้านล่างก่อนลากกรอบ", 2500);

            return;

          }

          if (e.cancelable) e.preventDefault();

          dragging = true;

          const pt = getPctCoords(e);

          startX = pt.x;

          startY = pt.y;

        }

        function onMove(e) {

          if (!dragging || realCamRoi.locked) return;

          if (e.cancelable) e.preventDefault();

          const pt = getPctCoords(e);

          const nx = Math.min(startX, pt.x);

          const ny = Math.min(startY, pt.y);

          const nw = Math.max(12, Math.abs(pt.x - startX));

          const nh = Math.max(12, Math.abs(pt.y - startY));

          realCamRoi.x = Math.max(0, Math.min(90, nx));

          realCamRoi.y = Math.max(0, Math.min(90, ny));

          realCamRoi.w = Math.min(100 - realCamRoi.x, nw);

          realCamRoi.h = Math.min(100 - realCamRoi.y, nh);

          syncSettingsCamRoiSliders();

          const rawImg = document.getElementById("settings-cam-raw-img");

          if (rawImg && rawImg.naturalWidth) renderSettingsCalibrationFrame(rawImg);

        }

        function onUp() {

          dragging = false;

        }



        roiCanvas.addEventListener("mousedown", onDown);

        roiCanvas.addEventListener("mousemove", onMove);

        window.addEventListener("mouseup", onUp);

        roiCanvas.addEventListener("touchstart", onDown, { passive: false });

        roiCanvas.addEventListener("touchmove", onMove, { passive: false });

        window.addEventListener("touchend", onUp);

      });

    })();



    // ------------------------------------------------------------------------

    // SYNCHRONIZED S-METER DISPLAY (CLASSIC BARS & SCOPE DOTS)

    // ------------------------------------------------------------------------

    function setSMeter(bars) {

      if (!isLoggedIn) bars = 0; // ล็อกเข็ม S-Meter เป็น 0 ทันทีหากยังไม่ได้ Login

      // Classic 12 bars

      for (let i = 1; i <= 12; i++) {

        const b = document.getElementById(`c-bar-${i}`);

        if (b) b.className = i <= bars ? "meter-bar active" : "meter-bar";

      }

      // Scope 12 dots

      for (let i = 1; i <= 12; i++) {

        const dot = document.getElementById(`sd-${i}`);

        if (dot) {

          if (i <= bars) {

            dot.className = i > 8 ? "s-dot on-red" : "s-dot on-green";

          } else {

            dot.className = "s-dot";

          }

        }

      }

    }



    // ------------------------------------------------------------------------

    // PTT TRANSMISSION & AUDIO CONTROLS (WITH LOGIN INTERLOCK)

    // ------------------------------------------------------------------------

    btnPtt = document.getElementById("btn-ptt");

    currentSpeakerText = document.getElementById("current-speaker-text");

    pttSubText = document.getElementById("ptt-sub-text");



    classicTagTx = document.getElementById("c-tag-tx");

    classicTagBusy = document.getElementById("c-tag-busy");

    scopeBadgeTx = document.getElementById("badge-tx");

    scopeBadgeBusy = document.getElementById("badge-busy");



    function startTx() {

      // 1. Check Login Authentication Interlock

      if (!isLoggedIn || !myCallsign) {

        handleDirectLogin();

        return;

      }



      // 2. Check Station Connection Interlock (Blocked if ESP32 power is disconnected)

      if (!isStationConnected) {

        showToast("⚠️ ไม่สามารถส่งวิทยุได้: >Server Connection Lost<", 3500);

        return;

      }



      // 3. Check PTT Key Lock

      if (isPttLocked) {

        showToast("🔒 คีย์ PTT ถูกล็อคอยู่ (แตะรูปกุญแจเพื่อปลดล็อค)", 2000);

        return;

      }



      // 4. Check Multi-User PTT Floor Control (Mutual Exclusion)

      if (activeRemoteTxUser && activeRemoteTxUser !== myCallsign) {

        showToast(`ช่องไม่ว่าง(${activeRemoteTxUser} กำลังส่ง)`, 2000);

        return;

      }



      if (isPttPressed) return;

      isPttPressed = true;

      isTxActive = true;

      isRxActive = false;

      const cBusy = document.getElementById("c-tag-busy");

      const sBusy = document.getElementById("badge-busy");

      const cTx = document.getElementById("c-tag-tx");

      const sTx = document.getElementById("badge-tx");

      const pttBtn = document.getElementById("btn-ptt") || btnPtt;

      if (cBusy) cBusy.classList.remove("active");

      if (sBusy) sBusy.classList.remove("active");

      if (classicTagBusy) classicTagBusy.classList.remove("active");

      if (scopeBadgeBusy) scopeBadgeBusy.classList.remove("active");

      if (pttBtn) pttBtn.classList.add("active");

      if (cTx) cTx.classList.add("active");

      if (sTx) sTx.classList.add("active");



      setSMeter(12); // Full power +60dB

      currentSpeakerText.innerHTML = `<span style="color:#ef4444; font-weight:800;">(Radio TX)</span>`;

      pttSubText.innerText = isPttToggleMode ? "กำลังส่งสัญญาณเสียง (กดอีกครั้งเพื่อหยุด)" : "กำลังส่งสัญญาณเสียง (TX ON AIR)";

      const mainLbl = document.getElementById("ptt-main-label");

      if (mainLbl) mainLbl.innerText = isPttToggleMode ? "TX ON AIR (กดเพื่อหยุด)" : "TX ON AIR (กำลังส่ง)";



      renderOnlineUsers(myCallsign);

      updateMicUI("capturing");

      updateOperatorStatus("TALKING");



      playStartFx();



      // Hook for Android Native App

      if (window.NativeBridge) {

        try {

          window.NativeBridge.startPtt();

        } catch(e) {

          console.warn(e);

        }

        return;

      }



      if (ws && ws.readyState === WebSocket.OPEN) {

        ws.send(JSON.stringify({ type: "PTT_DOWN", user: myCallsign }));

      }



      // หากไมค์ยังไม่ได้เปิด ให้ลองเปิด หรือส่งเสียงสังเคราะห์ทดสอบแทน

      if (micPermissionGranted && micStream) {

        // จัดการส่งผ่าน micProcessor.onaudioprocess โดยอัตโนมัติ

      } else {

        initMicrophone(false).then((ok) => {

          if (!ok && isTxActive) {

            startSyntheticTx();

          }

        });

      }

    }



    function stopTx() {

      if (!isPttPressed) return;

      isPttPressed = false;

      isTxActive = false;

      const cTx = document.getElementById("c-tag-tx") || classicTagTx;

      const sTx = document.getElementById("badge-tx") || scopeBadgeTx;

      const pttBtn = document.getElementById("btn-ptt") || btnPtt;

      if (pttBtn) pttBtn.classList.remove("active");

      if (cTx) cTx.classList.remove("active");

      if (sTx) sTx.classList.remove("active");



      if (testAudioInterval) {

        clearInterval(testAudioInterval);

        testAudioInterval = null;

      }



      updateMicUI(micPermissionGranted || window.NativeBridge ? "ready" : "fallback");



      setSMeter(0);

      currentSpeakerText.innerText = "(RadioSTB)";

      updatePttKeyUI();



      renderOnlineUsers(null);

      updateOperatorStatus(isLoggedIn ? "STANDBY" : "OFFLINE");



      playEndFx();



      // Hook for Android Native App

      if (window.NativeBridge) {

        try {

          window.NativeBridge.stopPtt();

        } catch(e) {

          console.warn(e);

        }

        return;

      }



      if (ws && ws.readyState === WebSocket.OPEN) {

        ws.send(JSON.stringify({ type: "PTT_UP", user: myCallsign }));

      }

    }



    function setVisualPttState(active) {

      if (active) {

        if (isTxActive && isPttPressed) return;

        isPttPressed = true;

        isTxActive = true;

        isRxActive = false;

        nextRxPlayTime = 0;

        const cBusy = document.getElementById("c-tag-busy");

        const sBusy = document.getElementById("badge-busy");

        const cTx = document.getElementById("c-tag-tx") || classicTagTx;

        const sTx = document.getElementById("badge-tx") || scopeBadgeTx;

        const pttBtn = document.getElementById("btn-ptt") || btnPtt;

        if (cBusy) cBusy.classList.remove("active");

        if (sBusy) sBusy.classList.remove("active");

        if (classicTagBusy) classicTagBusy.classList.remove("active");

        if (scopeBadgeBusy) scopeBadgeBusy.classList.remove("active");

        if (pttBtn) pttBtn.classList.add("active");

        if (cTx) cTx.classList.add("active");

        if (sTx) sTx.classList.add("active");

        setSMeter(12);

        if (currentSpeakerText) currentSpeakerText.innerHTML = `<span style="color:#ef4444; font-weight:800;">(Radio TX)</span>`;

        if (pttSubText) pttSubText.innerText = isPttToggleMode ? "กำลังส่งสัญญาณเสียง (กดอีกครั้งเพื่อหยุด)" : "กำลังส่งสัญญาณเสียง (TX ON AIR)";

        const mainLbl = document.getElementById("ptt-main-label");

        if (mainLbl) mainLbl.innerText = isPttToggleMode ? "TX ON AIR (กดเพื่อหยุด)" : "TX ON AIR (กำลังส่ง)";

        renderOnlineUsers(myCallsign);

        updateMicUI("capturing");

        updateOperatorStatus("TALKING");

        playStartFx();

      } else {

        if (!isTxActive && !isPttPressed) return;

        isPttPressed = false;

        isTxActive = false;

        const cTx = document.getElementById("c-tag-tx") || classicTagTx;

        const sTx = document.getElementById("badge-tx") || scopeBadgeTx;

        const pttBtn = document.getElementById("btn-ptt") || btnPtt;

        if (pttBtn) pttBtn.classList.remove("active");

        if (cTx) cTx.classList.remove("active");

        if (sTx) sTx.classList.remove("active");

        const cBusy = document.getElementById("c-tag-busy");

        const sBusy = document.getElementById("badge-busy");

        if (cBusy) cBusy.classList.remove("active");

        if (sBusy) sBusy.classList.remove("active");

        if (classicTagBusy) classicTagBusy.classList.remove("active");

        if (scopeBadgeBusy) scopeBadgeBusy.classList.remove("active");

        setSMeter(0);

        if (currentSpeakerText) currentSpeakerText.innerText = "(RadioSTB)";

        updatePttKeyUI();

        renderOnlineUsers(null);

        let readyMicLabel = undefined;
        try {
          if (window.NativeBridge && typeof window.NativeBridge.getActiveMicName === "function") {
            readyMicLabel = window.NativeBridge.getActiveMicName() || undefined;
          }
        } catch (e) {}
        updateMicUI("ready", readyMicLabel);

        updateOperatorStatus(isLoggedIn ? "STANDBY" : "OFFLINE");

        playEndFx();

      }

    }



    // Touch & Mouse Listeners for On-Screen PTT Button (Section 4.1)

    let lastPttTouchTime = 0;



    function handlePttDown(e) {

      if (e && e.cancelable) e.preventDefault();

      if (!isLoggedIn) {

        handleDirectLogin();

        return;

      }

      if (!isStationConnected) {

        showToast("⚠️ ไม่สามารถส่งวิทยุได้: >Server Connection Lost<", 3500);

        return;

      }

      if (isPttLocked) {

        showToast("🔒 คีย์ PTT ถูกล็อคอยู่ (แตะรูปกุญแจเพื่อปลดล็อค)", 2000);

        return;

      }

      if (activeRemoteTxUser && activeRemoteTxUser !== myCallsign) {

        showToast(`ช่องไม่ว่าง(${activeRemoteTxUser} กำลังส่ง)`, 2000);

        return;

      }

      if (isPttToggleMode) {

        // TOGGLE ON: กด 1 ครั้งเพื่อพูด กดอีกครั้งเพื่อหยุด

        if (isTxActive) {

          stopTx();

        } else {

          startTx();

        }

      } else {

        // TOGGLE OFF: กดค้างเพื่อพูด

        if (!isPttPressed) {

          startTx();

        }

      }

    }



    function handlePttUp(e) {

      if (e && e.cancelable) e.preventDefault();

      if (isPttToggleMode) {

        // In TOGGLE mode, releasing the button does NOT stop transmission

        return;

      }

      // In Momentary mode, releasing stops transmission

      if (isPttPressed) {

        stopTx();

      }

    }



    // Modern Pointer Events with Pointer Capture (Prevents premature release when dragging or moving on Desktop/Touch)

    btnPtt.addEventListener("pointerdown", (e) => {

      if (e.pointerType === "mouse" && e.button !== 0) return; // Only primary mouse button

      if (e.cancelable) e.preventDefault();

      try { btnPtt.setPointerCapture(e.pointerId); } catch(err) {}

      lastPttTouchTime = Date.now();

      handlePttDown(e);

    });



    btnPtt.addEventListener("pointerup", (e) => {

      if (e.pointerType === "mouse" && e.button !== 0) return;

      if (e.cancelable) e.preventDefault();

      try { btnPtt.releasePointerCapture(e.pointerId); } catch(err) {}

      handlePttUp(e);

    });



    btnPtt.addEventListener("pointercancel", (e) => {

      try { btnPtt.releasePointerCapture(e.pointerId); } catch(err) {}

      handlePttUp(e);

    });



    btnPtt.addEventListener("contextmenu", (e) => {

      e.preventDefault();

    });



    // RX Simulation Toggle (by clicking BUSY tag in either view)

    function toggleRxSimulation() {

      if (isTxActive) return;

      isRxActive = !isRxActive;



      if (isRxActive) {

        classicTagBusy.classList.add("active");

        scopeBadgeBusy.classList.add("active");

        setSMeter(9); // S9

        currentSpeakerText.innerHTML = `<span style="color:#10b981; font-weight:800;">(Radio RX)</span>`;

        pttSubText.innerText = "กำลังรับฟังเสียง...";

        renderOnlineUsers(null);

      } else {

        classicTagBusy.classList.remove("active");

        scopeBadgeBusy.classList.remove("active");

        setSMeter(0);

        currentSpeakerText.innerText = "(RadioSTB)";

        updatePttKeyUI();

        renderOnlineUsers(null);

      }

    }



    // ------------------------------------------------------------------------

    // HARDWARE KEY LISTENER & VALIDATION

    // ------------------------------------------------------------------------

    function isKeyMatchConfiguredPtt(code, name) {

      if (!pttKeyCode && !pttKeyName) return false;

      const targetCode = (pttKeyCode || "").toLowerCase();

      const targetName = (pttKeyName || "").toLowerCase();

      const c = (code || "").toLowerCase();

      const n = (name || "").toLowerCase();



      if (c && targetCode && c === targetCode) return true;

      if (n && targetName && n === targetName) return true;

      if (c && targetName && c === targetName) return true;

      if (n && targetCode && n === targetCode) return true;



      // Special aliases for volume keys

      if ((targetCode === "audiovolumedown" || targetName === "volumedown") &&

          (c === "audiovolumedown" || n === "volumedown")) return true;

      if ((targetCode === "audiovolumeup" || targetName === "volumeup") &&

          (c === "audiovolumeup" || n === "volumeup")) return true;



      return false;

    }



    function isHardwarePttMatch(e) {

      if (!useHardwarePtt || !isLoggedIn) return false;

      return isKeyMatchConfiguredPtt(e.code, e.key);

    }



    // Native Android Hardware Key Handler (invoked directly from MainActivity.kt)

    window.onNativeHardwareKey = function(code, name, label, isDown, repeat) {

      console.log("[NativeKey]", code, name, label, "isDown=" + isDown, "isCapturing=" + isCapturingKey);

      if (isCapturingKey) {

        if (isDown) {

          if (name === "Escape" || code === "Escape") {

            cancelKeyCapture();

            return true;

          }

          saveLearnedKey(code, name, label);

        }

        return true;

      }



      if (!useHardwarePtt || !isLoggedIn) return false;



      if (!isStationConnected) {

        if (isDown && !repeat) {

          showToast("⚠️ ไม่สามารถส่งวิทยุได้: >Server Connection Lost<", 3500);

        }

        return true;

      }



      if (isKeyMatchConfiguredPtt(code, name)) {

        if (isDown) {

          if (isPttLocked) {

            if (!repeat) showToast("🔒 คีย์ PTT ถูกล็อคอยู่ (แตะรูปกุญแจเพื่อปลดล็อค)", 2000);

            return true;

          }

          if (activeRemoteTxUser && activeRemoteTxUser !== myCallsign) {

            if (!repeat) showToast(`ช่องไม่ว่าง(${activeRemoteTxUser} กำลังส่ง)`, 2000);

            return true;

          }

          if (!repeat) {

            if (isPttToggleMode) {

              if (isTxActive) stopTx();

              else startTx();

            } else {

              if (!isPttPressed) startTx();

            }

          }

        } else {

          if (!isPttToggleMode && isPttPressed) {

            stopTx();

          }

        }

        return true;

      }

      return false;

    };



    window.addEventListener("keydown", (e) => {

      // 1. In Key Learn mode

      if (isCapturingKey) {

        e.preventDefault();

        e.stopPropagation();

        if (e.key === "Escape") {

          cancelKeyCapture();

          return;

        }

        saveLearnedKey(e.code, e.key);

        return;

      }



      // Ignore when typing in inputs/selects

      const tag = e.target ? e.target.tagName : "";

      if (tag === "INPUT" || tag === "SELECT" || tag === "TEXTAREA") return;



      // Configured Hardware / Media key trigger ONLY

      if (useHardwarePtt && isHardwarePttMatch(e)) {

        e.preventDefault();

        if (isPttLocked) {

          if (!e.repeat) showToast("🔒 คีย์ PTT ถูกล็อคอยู่ (แตะรูปกุญแจเพื่อปลดล็อค)", 2000);

          return;

        }

        if (activeRemoteTxUser && activeRemoteTxUser !== myCallsign) {

          if (!e.repeat) showToast(`ช่องไม่ว่าง(${activeRemoteTxUser} กำลังส่ง)`, 2000);

          return;

        }

        if (!e.repeat) {

          if (isPttToggleMode) {

            if (isTxActive) stopTx();

            else startTx();

          } else {

            if (!isPttPressed) startTx();

          }

        }

      }

    });



    window.addEventListener("keyup", (e) => {

      if (isCapturingKey) return;

      if (useHardwarePtt && isHardwarePttMatch(e)) {

        if (!isPttToggleMode && isPttPressed) {

          e.preventDefault();

          stopTx();

        }

      }

    });



    // ------------------------------------------------------------------------

    // REAL-TIME FFT SPECTRUM & WATERFALL CANVAS RENDERING ENGINE

    // ------------------------------------------------------------------------

    const canvas = document.getElementById("scopeCanvas");

    const ctx = canvas.getContext("2d");



    const NUM_BINS = 180;

    let spectrumData = new Float32Array(NUM_BINS);

    let peakHoldData = new Float32Array(NUM_BINS);



    // Off-screen canvas for persistent scrolling waterfall

    const wfCanvas = document.createElement("canvas");

    wfCanvas.width = canvas.width;

    wfCanvas.height = 70;

    const wfCtx = wfCanvas.getContext("2d");

    wfCtx.fillStyle = "#02040a";

    wfCtx.fillRect(0, 0, wfCanvas.width, wfCanvas.height);



    let waterfallSpeed = 2;

    let scopeAnimId = null;



    // Pre-calculate Heat Map Color Palette (256 RGB values)

    const colorPalette = [];

    for (let i = 0; i < 256; i++) {

      const norm = i / 255;

      let r = 0, g = 0, b = 0;

      if (norm < 0.2) {

        r = 2; g = Math.floor(norm * 250); b = Math.floor(40 + norm * 450);

      } else if (norm < 0.45) {

        const t = (norm - 0.2) / 0.25;

        r = 0; g = Math.floor(50 + t * 180); b = Math.floor(130 + t * 125);

      } else if (norm < 0.7) {

        const t = (norm - 0.45) / 0.25;

        r = Math.floor(t * 80); g = Math.floor(220 + t * 35); b = Math.floor(255 * (1 - t));

      } else if (norm < 0.88) {

        const t = (norm - 0.7) / 0.18;

        r = Math.floor(80 + t * 175); g = 255; b = 0;

      } else {

        const t = (norm - 0.88) / 0.12;

        r = 255; g = Math.floor(255 * (1 - t * 0.7)); b = Math.floor(t * 220);

      }

      colorPalette.push(`rgb(${Math.min(255,r)},${Math.min(255,g)},${Math.min(255,b)})`);

    }



    const SPEC_H = 88;

    const WF_H = 70;

    const CENTER_BIN = Math.floor(NUM_BINS / 2);



    function updateSimulationData() {

      if (!isLoggedIn) {

        if (spectrumData) spectrumData.fill(0);

        if (peakHoldData) peakHoldData.fill(0);

        return;

      }

      for (let i = 0; i < NUM_BINS; i++) {

        // Base Gaussian noise floor (~ -80dB)

        let noise = 8 + (Math.random() * 6 - 3);



        // Transmitter Carrier (TX) -> exact center (+60dB)

        if (isTxActive) {

          const dist = Math.abs(i - CENTER_BIN);

          if (dist < 8) {

            const voiceMod = (Math.sin(Date.now() * 0.02 + i) + Math.cos(Date.now() * 0.035)) * 4;

            const shape = Math.exp(-0.5 * Math.pow(dist / 2.0, 2));

            noise += (75 + voiceMod) * shape;

          }

        }

        // Receiver Signal (RX) -> exact center (S9 ~ +20dB)

        else if (isRxActive) {

          const dist = Math.abs(i - CENTER_BIN);

          if (dist < 6) {

            const voiceMod = Math.random() * 5;

            const shape = Math.exp(-0.5 * Math.pow(dist / 1.8, 2));

            noise += (58 + voiceMod) * shape;

          }

        }



        spectrumData[i] = spectrumData[i] * 0.65 + noise * 0.35;

        if (spectrumData[i] > peakHoldData[i]) {

          peakHoldData[i] = spectrumData[i];

        } else {

          peakHoldData[i] = Math.max(0, peakHoldData[i] - 0.45);

        }

      }

    }



    function renderStaticScope() {

      if (!ctx || !canvas) return;

      ctx.fillStyle = "#02040a";

      ctx.fillRect(0, 0, canvas.width, SPEC_H);



      // Grid Lines

      ctx.strokeStyle = "rgba(30, 41, 59, 0.4)";

      ctx.lineWidth = 1;

      for (let y = 14; y < SPEC_H; y += 18) {

        ctx.beginPath();

        ctx.moveTo(0, y);

        ctx.lineTo(canvas.width, y);

        ctx.stroke();

      }

      for (let x = 0; x <= canvas.width; x += canvas.width / 4) {

        ctx.beginPath();

        ctx.moveTo(x, 0);

        ctx.lineTo(x, SPEC_H);

        ctx.stroke();

      }



      // Center Carrier Guide Line

      ctx.strokeStyle = "rgba(56, 189, 248, 0.35)";

      ctx.setLineDash([3, 3]);

      ctx.beginPath();

      ctx.moveTo(canvas.width / 2, 0);

      ctx.lineTo(canvas.width / 2, SPEC_H);

      ctx.stroke();

      ctx.setLineDash([]);



      // Baseline flat line (zero signal motionless)

      ctx.strokeStyle = "rgba(56, 189, 248, 0.35)";

      ctx.lineWidth = 1.2;

      ctx.beginPath();

      ctx.moveTo(0, SPEC_H - 1);

      ctx.lineTo(canvas.width, SPEC_H - 1);

      ctx.stroke();



      // Clear waterfall to motionless dark canvas

      if (wfCtx && wfCanvas) {

        wfCtx.fillStyle = "#02040a";

        wfCtx.fillRect(0, 0, wfCanvas.width, wfCanvas.height);

        ctx.drawImage(wfCanvas, 0, SPEC_H);

      }



      // Divider Line

      ctx.strokeStyle = "#38bdf8";

      ctx.lineWidth = 1;

      ctx.beginPath();

      ctx.moveTo(0, SPEC_H);

      ctx.lineTo(canvas.width, SPEC_H);

      ctx.stroke();



      if (spectrumData) spectrumData.fill(0);

      if (peakHoldData) peakHoldData.fill(0);

    }



    function renderScope() {

      if (!isLoggedIn) {

        stopScopeAnimation();

        renderStaticScope();

        return;

      }



      updateSimulationData();



      ctx.fillStyle = "#02040a";

      ctx.fillRect(0, 0, canvas.width, SPEC_H);



      // Grid Lines

      ctx.strokeStyle = "rgba(30, 41, 59, 0.4)";

      ctx.lineWidth = 1;

      for (let y = 14; y < SPEC_H; y += 18) {

        ctx.beginPath();

        ctx.moveTo(0, y);

        ctx.lineTo(canvas.width, y);

        ctx.stroke();

      }

      for (let x = 0; x <= canvas.width; x += canvas.width / 4) {

        ctx.beginPath();

        ctx.moveTo(x, 0);

        ctx.lineTo(x, SPEC_H);

        ctx.stroke();

      }



      // Center Carrier Guide Line

      ctx.strokeStyle = "rgba(56, 189, 248, 0.35)";

      ctx.setLineDash([3, 3]);

      ctx.beginPath();

      ctx.moveTo(canvas.width / 2, 0);

      ctx.lineTo(canvas.width / 2, SPEC_H);

      ctx.stroke();

      ctx.setLineDash([]);



      const stepX = canvas.width / (NUM_BINS - 1);



      // Spectrum Filled Curve

      ctx.beginPath();

      ctx.moveTo(0, SPEC_H);

      for (let i = 0; i < NUM_BINS; i++) {

        const val = Math.min(SPEC_H - 2, (spectrumData[i] / 95) * SPEC_H);

        const y = SPEC_H - val;

        ctx.lineTo(i * stepX, y);

      }

      ctx.lineTo(canvas.width, SPEC_H);

      ctx.closePath();



      const grad = ctx.createLinearGradient(0, 0, 0, SPEC_H);

      if (isTxActive) {

        grad.addColorStop(0, "rgba(239, 68, 68, 0.8)");

        grad.addColorStop(0.5, "rgba(249, 115, 22, 0.4)");

        grad.addColorStop(1, "rgba(15, 23, 42, 0.1)");

      } else {

        grad.addColorStop(0, "rgba(56, 189, 248, 0.85)");

        grad.addColorStop(0.5, "rgba(16, 185, 129, 0.35)");

        grad.addColorStop(1, "rgba(15, 23, 42, 0.1)");

      }

      ctx.fillStyle = grad;

      ctx.fill();



      // Spectrum Top Stroke

      ctx.beginPath();

      for (let i = 0; i < NUM_BINS; i++) {

        const val = Math.min(SPEC_H - 2, (spectrumData[i] / 95) * SPEC_H);

        const y = SPEC_H - val;

        if (i === 0) ctx.moveTo(0, y);

        else ctx.lineTo(i * stepX, y);

      }

      ctx.strokeStyle = isTxActive ? "#f87171" : "#38bdf8";

      ctx.lineWidth = 1.5;

      ctx.stroke();



      // Peak Hold Curve

      ctx.beginPath();

      for (let i = 0; i < NUM_BINS; i++) {

        const val = Math.min(SPEC_H - 2, (peakHoldData[i] / 95) * SPEC_H);

        const y = SPEC_H - val;

        if (i === 0) ctx.moveTo(0, y);

        else ctx.lineTo(i * stepX, y);

      }

      ctx.strokeStyle = "rgba(251, 191, 36, 0.65)";

      ctx.lineWidth = 1;

      ctx.stroke();



      // Scroll Waterfall downward

      wfCtx.drawImage(wfCanvas, 0, 0, wfCanvas.width, wfCanvas.height - waterfallSpeed, 0, waterfallSpeed, wfCanvas.width, wfCanvas.height - waterfallSpeed);



      // Draw newest horizontal spectrum line

      for (let i = 0; i < NUM_BINS; i++) {

        const intensity = Math.min(255, Math.floor((spectrumData[i] / 90) * 255));

        wfCtx.fillStyle = colorPalette[intensity];

        wfCtx.fillRect(i * stepX, 0, Math.ceil(stepX) + 1, waterfallSpeed);

      }



      // Blit Waterfall to main canvas

      ctx.drawImage(wfCanvas, 0, SPEC_H);



      // Divider Line

      ctx.strokeStyle = "#38bdf8";

      ctx.lineWidth = 1;

      ctx.beginPath();

      ctx.moveTo(0, SPEC_H);

      ctx.lineTo(canvas.width, SPEC_H);

      ctx.stroke();



      if (currentTheme === "scope" && isLoggedIn) {

        scopeAnimId = requestAnimationFrame(renderScope);

      }

    }



    function startScopeAnimation() {

      if (!isLoggedIn) {

        stopScopeAnimation();

        renderStaticScope();

        return;

      }

      if (!scopeAnimId) {

        scopeAnimId = requestAnimationFrame(renderScope);

      }

    }



    function stopScopeAnimation() {

      if (scopeAnimId) {

        cancelAnimationFrame(scopeAnimId);

        scopeAnimId = null;

      }

    }



    // ------------------------------------------------------------------------

    // WEBSOCKET INTEGRATION WITH ESP32-S3 GATEWAY

    // ------------------------------------------------------------------------

    let ws = null;

    let wsHeartbeatTimer = null;

    let wsWatchdogTimer = null;

    let wsReconnectTimer = null;

    let lastServerResponseMs = 0;

    const SERVER_WARN_TIMEOUT_MS = 5000;  // 5 วินาที: แจ้งเตือนหน้าปัดว่าติดต่อ Server ไม่ได้ (ระงับคีย์ส่ง)

    const SERVER_HARD_TIMEOUT_MS = 12000; // 12 วินาที: ตัดและรีเซ็ต Socket เชื่อมต่อใหม่



    let isWarningStationState = false;

    function updateStationConnectionWarning(isWarning, warningText) {

      if (isWarning) {

        // When actively transmitting (PTT pressed or latched in Toggle mode), soft warning must NEVER abort TX!
        if (isTxActive || isPttPressed) {
          return;
        }

        if (isWarningStationState) return;

        isWarningStationState = true;

        const pill = document.getElementById("conn-pill");

        if (pill) {

          pill.style.background = "rgba(180, 83, 9, 0.7)";

          pill.style.borderColor = "#f59e0b";

          pill.style.color = "#fef08a";

          document.getElementById("conn-text").innerText = "RECONNECTING";

        }

        updateHeaderConnectionUI(false);

        const currentSpeakerText = document.getElementById("current-speaker-text");

        if (currentSpeakerText) {

          currentSpeakerText.innerHTML = `<span style="color:#f59e0b; font-weight:800;">⚠️ ขาดการติดต่อกับกล่องสถานี (${warningText || "ติดต่อ Server ไม่ได้เกิน 5 วินาที"})</span>`;

        }

        const pttSubText = document.getElementById("ptt-sub-text");

        if (pttSubText) {

          pttSubText.innerText = "กำลังตรวจสอบสัญญาณกับ Server... (คีย์ส่งถูกระงับชั่วคราว)";

        }

        // Soft connection warning never stops active transmission

      } else {

        // DO NOT reset UI to standby if user is actively transmitting!
        if (isTxActive || isPttPressed) {
          isWarningStationState = false;
          return;
        }

        if (!isWarningStationState) return;

        isWarningStationState = false;

        const pill = document.getElementById("conn-pill");

        if (pill) {

          pill.style.background = "rgba(6, 78, 59, 0.7)";

          pill.style.borderColor = "#10b981";

          pill.style.color = "#6ee7b7";

          document.getElementById("conn-text").innerText = window.NativeBridge ? "CONNECTED (NATIVE)" : "CONNECTED";
        if (typeof syncMemoryChannelsFromStation === "function") syncMemoryChannelsFromStation(true);

        }

        updateHeaderConnectionUI(true);

        const currentSpeakerText = document.getElementById("current-speaker-text");

        if (currentSpeakerText) {

          currentSpeakerText.innerText = "(RadioSTB)";

        }

        const pttSubText = document.getElementById("ptt-sub-text");

        if (pttSubText) {

          pttSubText.innerText = isPttToggleMode ? "กด 1 ครั้งเพื่อพูด (กดอีกครั้งหยุด)" : "กดค้างเพื่อส่งสัญญาณเสียง";

        }

      }

    }



    function startWsHeartbeat() {

      stopWsHeartbeat();

      lastServerResponseMs = Date.now();



      // 1. ส่ง PING ทุกๆ 2.0 วินาที พร้อมชื่อ User เพื่อรักษาสถานะออนไลน์

      wsHeartbeatTimer = setInterval(() => {

        if (ws && ws.readyState === WebSocket.OPEN) {

          try {

            const pingMsg = (isLoggedIn && myCallsign) ? 

              JSON.stringify({ type: "PING", user: myCallsign }) : 

              JSON.stringify({ type: "PING" });

            ws.send(pingMsg);

          } catch(e) {}

        }

      }, 2000);



      // 2. Watchdog ตรวจสอบสถานะ Server ทุก 1 วินาที

      wsWatchdogTimer = setInterval(() => {

        if (window.NativeBridge) {
          // In Android Native app mode, GatewaySocket.kt manages its own network watchdog
          return;
        }

        if (isTxActive || isPttPressed) {
          lastServerResponseMs = Date.now();
          return;
        }

        if (!isStationConnected || !ws || ws.readyState !== WebSocket.OPEN) return;

        const now = Date.now();

        const elapsed = now - lastServerResponseMs;



        if (elapsed > SERVER_HARD_TIMEOUT_MS) {

          console.warn(`[Watchdog] Hard timeout (${elapsed} ms > 12s). Reconnecting socket...`);

          if (ws) {
            try {
              ws.onopen = null;
              ws.onmessage = null;
              ws.onerror = null;
              ws.onclose = null;
              ws.close();
            } catch(e){}
          }

          ws = null;

          onNativeSocketDisconnected("ขาดการติดต่อกับกล่องสถานีเกิน 12 วินาที");

          if (isLoggedIn) {

            if (wsReconnectTimer) clearTimeout(wsReconnectTimer);

            wsReconnectTimer = setTimeout(connectGateway, 2000);

          }

        } else if (elapsed > SERVER_WARN_TIMEOUT_MS) {

          // ขาดการติดต่อเกิน 5 วินาที: แสดงสถานะเตือนบนหน้าจอทันที แต่ยังไม่ตัด Socket

          updateStationConnectionWarning(true, "ติดต่อ Server ไม่ได้เกิน 5 วินาที");

        } else {

          // สัญญาณตอบกลับปกติ: เคลียร์สถานะเตือน

          updateStationConnectionWarning(false);

        }

      }, 1000);

    }



    function stopWsHeartbeat() {

      if (wsHeartbeatTimer) {

        clearInterval(wsHeartbeatTimer);

        wsHeartbeatTimer = null;

      }

      if (wsWatchdogTimer) {

        clearInterval(wsWatchdogTimer);

        wsWatchdogTimer = null;

      }

      isWarningStationState = false;

    }



    function connectGateway(customHost, customPort) {

      const host = (customHost || localStorage.getItem("kclink_ddns_host") || localStorage.getItem("kclink_box_ip") || "").trim();

      const port = (customPort || localStorage.getItem("kclink_ddns_port") || "80").trim();



      if (window.NativeBridge) {

        if (!host) {

          console.log("[NativeBridge] No host configured yet");

          return;

        }

        try {

          window.NativeBridge.connectGateway(host, port, myCallsign || "E20JMO");

        } catch(e) {

          console.warn(e);

        }

        updateMicUI("ready", "ไมค์ Native");

        return;

      }



      if (window.location.protocol === "file:") return;

      const cleanHost = host.replace(/^https?:\/\//i, '').replace(/^wss?:\/\//i, '').trim().split('/')[0];

      let targetHost = cleanHost ? `${cleanHost}:${port}` : window.location.host;



      // Smart LAN fallback: If browsing directly from a LAN host (e.g. 192.168.1.245 or local IP),

      // connect directly to current host to avoid home router NAT loopback drops:

      if (window.location.hostname && !window.location.href.startsWith("file:")) {

        if (window.location.hostname.match(/^192\.168\./) || window.location.hostname === "localhost" || window.location.hostname === "127.0.0.1") {

          if (window.location.port !== "8888") {

            targetHost = window.location.host;

          }

        }

      }



      const wsProtocol = window.location.protocol === "https:" ? "wss:" : "ws:";



      try {

        stopWsHeartbeat();

        if (wsReconnectTimer) {
          clearTimeout(wsReconnectTimer);
          wsReconnectTimer = null;
        }

        if (ws) {

          try {
            // Detach handlers BEFORE closing so the old socket's async onclose never triggers a 2.5s reconnect loop!
            ws.onopen = null;
            ws.onmessage = null;
            ws.onerror = null;
            ws.onclose = null;
            ws.close();
          } catch(e){}

          ws = null;

        }

        console.log(`[WS] Connecting to: ${wsProtocol}//${targetHost}/ws`);

        const sock = new WebSocket(`${wsProtocol}//${targetHost}/ws`);

        ws = sock;

        sock.binaryType = "arraybuffer";



        sock.onopen = () => {

          if (ws !== sock) return;

          lastServerResponseMs = Date.now();

          if (disconnectDebounceTimer) {

            clearTimeout(disconnectDebounceTimer);

            disconnectDebounceTimer = null;

          }

          isStationConnected = true;

          console.log(`[WS] Connected successfully to ${targetHost}`);

          startWsHeartbeat();

          const pill = document.getElementById("conn-pill");

          if (pill) {

            pill.style.background = "rgba(6, 78, 59, 0.7)";

            pill.style.borderColor = "#10b981";

            pill.style.color = "#6ee7b7";

            document.getElementById("conn-text").innerText = "CONNECTED";

          }

          updateHeaderConnectionUI(true);

          if (isLoggedIn && myCallsign) {

            sock.send(JSON.stringify({ type: "USER_LOGIN", user: myCallsign, security_code: getActiveSecurityCode() }));

            sock.send(JSON.stringify({ type: "GET_USERS" }));

          }

          if (typeof syncMemoryChannelsFromStation === "function") syncMemoryChannelsFromStation(true);
        };



        sock.onmessage = (event) => {

          if (ws !== sock) return;

          lastServerResponseMs = Date.now();

          if (event.data instanceof ArrayBuffer) {

            playIncomingAudioChunk(event.data);

          } else if (typeof event.data === "string") {

            try {

              const msg = JSON.parse(event.data);

              if (msg.type === "PONG") return; // Heartbeat response

              handleGatewayMessage(msg);

            } catch (e) {}

          }

        };



        sock.onclose = (event) => {

          if (ws !== sock) return;

          stopWsHeartbeat();

          console.log(`[WS] Disconnected: code=${event.code}, reason='${event.reason}'`);

          onNativeSocketDisconnected(event.reason || "Closed");

          if (isLoggedIn) {

            if (wsReconnectTimer) clearTimeout(wsReconnectTimer);

            wsReconnectTimer = setTimeout(connectGateway, 2500);

          }

        };



        sock.onerror = (err) => {

          if (ws !== sock) return;

          console.warn("[WS] Socket error:", err);

        };

      } catch(e) {

        console.warn(e);

      }

    }



    // ------------------------------------------------------------------------

    // NATIVE ANDROID BRIDGE EVENT CALLBACKS

    // ------------------------------------------------------------------------

    function onNativeSocketConnected() {

      if (disconnectDebounceTimer) {

        clearTimeout(disconnectDebounceTimer);

        disconnectDebounceTimer = null;

      }

      isStationConnected = true;

      if (isLoggedIn && myCallsign && !onlineUsers.includes(myCallsign)) {

        onlineUsers.unshift(myCallsign);

        renderOnlineUsers();

      }

      const pill = document.getElementById("conn-pill");

      if (pill) {

        pill.style.background = "rgba(6, 78, 59, 0.7)";

        pill.style.borderColor = "#10b981";

        pill.style.color = "#6ee7b7";

        document.getElementById("conn-text").innerText = "CONNECTED (NATIVE)";

      }

      updateHeaderConnectionUI(true);

      updateOperatorStatus(isLoggedIn ? "STANDBY" : "OFFLINE");

      const currentSpeakerText = document.getElementById("current-speaker-text");

      if (currentSpeakerText) {

        currentSpeakerText.innerText = "(RadioSTB)";

      }

      const pttSubText = document.getElementById("ptt-sub-text");

      if (pttSubText) {

        pttSubText.innerText = isPttToggleMode ? "กด 1 ครั้งเพื่อพูด (กดอีกครั้งหยุด)" : "กดค้างเพื่อส่งสัญญาณเสียง";

      }

      showToast("✓ เชื่อมต่อสถานีสำเร็จ (Native Audio Active)", 3000);

      let activeMicLabel = "ไมค์ Native";
      try {
        if (window.NativeBridge && typeof window.NativeBridge.getActiveMicName === "function") {
          activeMicLabel = window.NativeBridge.getActiveMicName() || "ไมค์ Native";
        }
      } catch (e) {}
      updateMicUI("ready", activeMicLabel);

      if (typeof syncMemoryChannelsFromStation === "function") syncMemoryChannelsFromStation(true);

    }



    let disconnectDebounceTimer = null;

    function onNativeSocketDisconnected(reason) {

      isStationConnected = false;

      isWarningStationState = false;

      activeRemoteTxUser = "";
      updatePttLockUI();

      if (isTxActive) {

        try { stopTx(); } catch(e){}

      }



      const showOfflineNow = () => {

        if (isStationConnected) return;



        const pill = document.getElementById("conn-pill");

        if (pill) {

          pill.style.background = "rgba(127, 29, 29, 0.7)";

          pill.style.borderColor = "#ef4444";

          pill.style.color = "#fca5a5";

          document.getElementById("conn-text").innerText = "OFFLINE";

        }

        updateHeaderConnectionUI(false);

        updateOperatorStatus("OFFLINE");

        setSMeter(0);



        const currentSpeakerText = document.getElementById("current-speaker-text");

        if (currentSpeakerText) {

          currentSpeakerText.innerHTML = `<span style="color:#ef4444; font-weight:800;">>Server Connection Lost<</span>`;

        }

        const pttSubText = document.getElementById("ptt-sub-text");

        if (pttSubText) {

          pttSubText.innerText = "สถานีออฟไลน์ - ไม่สามารถส่งสัญญาณได้";

        }



        onlineUsers = isLoggedIn && myCallsign ? [myCallsign] : [];

        renderOnlineUsers();

        showToast("⚠️ " + (reason || "ขาดการเชื่อมต่อกับกล่องสถานี (ไฟดับหรือปิดเครื่อง)") + " - กำลังรอเชื่อมต่อใหม่...", 4000);

      };



      if (disconnectDebounceTimer) clearTimeout(disconnectDebounceTimer);

      disconnectDebounceTimer = setTimeout(showOfflineNow, 1200);

    }



    function handleGatewayMessage(msg) {

      if (!msg || typeof msg !== "object") return;

      if (msg.type === "ACTIVE_CHANNEL_UPDATED") {
        applyActiveChannelFromStation(msg);
        return;
      }



      if (msg.type === "MEMORY_CHANNELS_UPDATED") {
        const memContainer = document.getElementById("memory-channels-container");
        if (memContainer && memContainer.contains(document.activeElement)) {
          return;
        }
        if (Array.isArray(msg.channels) && msg.channels.length > 0) {
          MEMORY_CHANNELS = msg.channels;
          try {
            localStorage.setItem("kclink_memory_channels", JSON.stringify(MEMORY_CHANNELS));
          } catch(e) {}
          if (lastKnownStationActiveData) {
            applyActiveChannelFromStation(lastKnownStationActiveData);
          } else {
            updateFrequencyUI();
          }
          if (document.getElementById("settings-modal") && document.getElementById("settings-modal").classList.contains("open")) {
            renderMemoryChannelsUI();
          }
          console.log("[MEM_CH] Central broadcast received, updated channels:", MEMORY_CHANNELS);
        } else if (typeof syncMemoryChannelsFromStation === "function") {
          syncMemoryChannelsFromStation(true);
        }
        return;
      }

      if (msg.type === "AUDIO_DIAG") {

        if (typeof updateAudioDiagUI === "function") {

          updateAudioDiagUI(msg.rms, msg.peak, msg.thresh, msg.vox);

        }

        return;

      }



      // จัดการกรณี Server ปฏิเสธการล็อกอินเนื่องจากชื่อ User ซ้ำกัน

      if (msg.type === "LOGIN_REJECTED") {

        isLoggedIn = false;

        sessionStorage.setItem("kclink_logged_in", "false");

        localStorage.setItem("kclink_logged_in", "false");

        updateAuthUI();

        if (window.NativeBridge && typeof window.NativeBridge.setLoginState === "function") {

          window.NativeBridge.setLoginState(false, myCallsign || "");

        }

        if (msg.reason === "INVALID_SECURITY_CODE") {
          const secMsg = msg.message || "รหัสความปลอดภัยไม่ถูกต้อง กรุณาตรวจสอบในเมนู ตั้งค่า Server";
          showConnErrorModal(
            `🔐 <b>รหัสความปลอดภัยไม่ถูกต้อง</b><br><br>` +
            `<span style="color:#fbbf24; font-size:12.5px; line-height:1.5;">${secMsg}</span>`
          );
          showToast("🔐 รหัสความปลอดภัยไม่ถูกต้อง", 4000);
          return;
        }

        const rejectMsg = msg.message || `ชื่อ User '${msg.user || myCallsign}' มีผู้ใช้งานในระบบอยู่แล้ว กรุณาเปลี่ยนชื่อใหม่ในหน้าตั้งค่า`;

        showConnErrorModal(

          `⚠️ <b>ชื่อ User ซ้ำในระบบ</b><br><br>` +

          `<span style="color:#fbbf24; font-size:12.5px; line-height:1.5;">${rejectMsg}</span><br><br>` +

          `<button onclick="closeConnErrorModal(); openSettingsModal(true);" style="background:linear-gradient(135deg, #0284c7, #0369a1); color:#fff; border:none; padding:10px 18px; border-radius:8px; font-weight:700; cursor:pointer; font-size:12px; box-shadow:0 4px 12px rgba(2,132,199,0.4);">⚙️ ไปที่หน้าตั้งค่าเพื่อเปลี่ยนชื่อ User</button>`

        );

        showToast(`⚠️ ชื่อ User ซ้ำ: '${msg.user || myCallsign}' มีผู้ใช้งานในระบบแล้ว`, 4500);

        return;

      }



      if (!isLoggedIn) {

        isRxActive = false;

        setSMeter(0);

        if (msg.type === "STATE" || msg.type === "SMETER") {

          return; // เมื่อยังไม่ได้เข้าสู่ระบบ จะต้องไม่มีสัญญาณภาครับหรือการกระดิกของ S-Meter เข้ามา

        }

      }



      if (msg.type === "TOT_CONFIG") {
        if (msg.tot_sec !== undefined) {
          localStorage.setItem("kclink_ptt_tot_sec", String(msg.tot_sec));
          const selTot = document.getElementById("sel-ptt-tot");
          if (selTot) selTot.value = String(msg.tot_sec);
        }
        return;
      }

      if (msg.type === "TOT_TIMEOUT") {
        const timedUser = msg.user || "";
        const isMe = (!timedUser || timedUser === myCallsign);
        if ((isTxActive || isPttPressed) && isMe) {
          stopTx();
        }
        if (isMe && !window.NativeBridge && typeof playTotAlertTone === "function") {
          playTotAlertTone();
        }
        const sec = msg.tot_sec || 0;
        const txt = sec >= 60 && sec % 60 === 0 ? `${sec / 60} นาที` : `${sec} วินาที`;
        showToast(`⏱️ ตัดคีย์อัตโนมัติ (TOT ครบ ${txt})`, 3500);
        return;
      }

      if (msg.type === "VOX_CONFIG") {

        if (msg.threshold !== undefined) {

          localStorage.setItem("kclink_vox_threshold", msg.threshold);

          const selVox = document.getElementById("sel-vox-sens");

          if (selVox) {

            selVox.value = String(msg.threshold);

            const badge = document.getElementById("vox-sens-badge");

            if (badge && selVox.selectedIndex >= 0) {

              badge.innerText = selVox.options[selVox.selectedIndex].text.split(" - ")[0];

            }

          }

        }

        if (msg.hang !== undefined) {

          localStorage.setItem("kclink_vox_hang", msg.hang);

          const selHang = document.getElementById("sel-vox-hang");

          if (selHang) {

            selHang.value = String(msg.hang);

            const badgeHang = document.getElementById("vox-hang-badge");

            if (badgeHang && selHang.selectedIndex >= 0) {

              badgeHang.innerText = selHang.options[selHang.selectedIndex].text.split(" - ")[0];

            }

          }

        }

        return;

      }



      if (msg.type === "AUDIO_TONE_CONFIG") {
        // ย้าย 3-Band EQ เป็นค่าเฉพาะเครื่อง/User แล้ว จึงไม่ให้ Server เขียนทับค่าในเครื่องนี้
        return;
      }



      if (msg.type === "PTT_DENIED") {
        const holder = (msg.holder && msg.holder !== "NONE" && msg.holder !== "RADIO_RX") ? msg.holder : "";
        if (holder && holder !== myCallsign) {
          activeRemoteTxUser = holder;
        }
        if (isTxActive || isPttPressed) {
          isPttPressed = false;
          isTxActive = false;
          if (testAudioInterval) {
            clearInterval(testAudioInterval);
            testAudioInterval = null;
          }
          const cTx = document.getElementById("c-tag-tx") || classicTagTx;
          const sTx = document.getElementById("badge-tx") || scopeBadgeTx;
          const pttBtn = document.getElementById("btn-ptt") || btnPtt;
          if (pttBtn) pttBtn.classList.remove("active");
          if (cTx) cTx.classList.remove("active");
          if (sTx) sTx.classList.remove("active");
          updateOperatorStatus(isLoggedIn ? "STANDBY" : "OFFLINE");
        }
        if (activeRemoteTxUser) {
          isRxActive = true;
          classicTagBusy.classList.add("active");
          scopeBadgeBusy.classList.add("active");
          setSMeter(10);
          currentSpeakerText.innerHTML = `<span style="color:#ef4444; font-weight:800;">${activeRemoteTxUser} (Radio TX)</span>`;
          updatePttKeyUI();
          renderOnlineUsers(activeRemoteTxUser);
          showToast(`ช่องไม่ว่าง(${activeRemoteTxUser} กำลังส่ง)`, 2000);
        } else {
          showToast("ช่องไม่ว่าง", 2000);
        }
        return;
      }

      if (msg.type === "STATE") {

        if (msg.state === "RADIO_RX") {

          activeRemoteTxUser = "";

          if (isTxActive || isPttPressed) return; // ขณะกำลังกดคีย์ส่งสัญญาณ ต้องไม่รับสัญญาณหรือแสดงสถานะรับวิทยุ (Simplex)

          isRxActive = true;

          classicTagBusy.classList.add("active");

          scopeBadgeBusy.classList.add("active");

          setSMeter(msg.bars || 2);

          currentSpeakerText.innerHTML = `<span style="color:#10b981; font-weight:800;">(Radio RX)</span>`;

          renderOnlineUsers(null);

        } else if (msg.state === "APP_TX") {

          if (msg.user && msg.user !== myCallsign) {

            activeRemoteTxUser = msg.user;

            // หากเกิด Race Condition กดพร้อมกัน เซิร์ฟเวอร์จะให้สิทธิ์คนที่มาก่อน ให้ยกเลิก TX ฝั่งเราทันที
            if (isTxActive || isPttPressed) {
              isPttPressed = false;
              isTxActive = false;
              if (testAudioInterval) {
                clearInterval(testAudioInterval);
                testAudioInterval = null;
              }
              const cTx = document.getElementById("c-tag-tx") || classicTagTx;
              const sTx = document.getElementById("badge-tx") || scopeBadgeTx;
              const pttBtn = document.getElementById("btn-ptt") || btnPtt;
              if (pttBtn) pttBtn.classList.remove("active");
              if (cTx) cTx.classList.remove("active");
              if (sTx) sTx.classList.remove("active");
              updateOperatorStatus(isLoggedIn ? "STANDBY" : "OFFLINE");
              showToast(`ช่องไม่ว่าง(${msg.user} กำลังส่ง)`, 2000);
            }

            isRxActive = true;

            classicTagBusy.classList.add("active");

            scopeBadgeBusy.classList.add("active");

            setSMeter(10);

            currentSpeakerText.innerHTML = `<span style="color:#ef4444; font-weight:800;">${msg.user} (Radio TX)</span>`;

            updatePttKeyUI();

            if (msg.user && !onlineUsers.includes(msg.user)) {

              onlineUsers.push(msg.user);

            }

            renderOnlineUsers(msg.user);

          } else if (msg.user === myCallsign) {

            activeRemoteTxUser = "";

          }

        } else if (msg.state === "IDLE") {

          activeRemoteTxUser = "";

          if (isTxActive || isPttPressed) return;

          isRxActive = false;

          nextRxPlayTime = 0;

          classicTagBusy.classList.remove("active");

          classicTagTx.classList.remove("active");

          scopeBadgeBusy.classList.remove("active");

          scopeBadgeTx.classList.remove("active");

          setSMeter(0);

          currentSpeakerText.innerText = "(RadioSTB)";

          updatePttKeyUI();

          renderOnlineUsers(null);

        }

      } else if (msg.type === "USER_LIST") {

        if (!isLoggedIn) {

          onlineUsers = [];

          renderOnlineUsers();

          return;

        }

        if (Array.isArray(msg.users)) {

          const cleanUsers = [];

          msg.users.forEach(u => {

            if (u && typeof u === "string") {

              const trimmed = u.trim();

              if (trimmed && !cleanUsers.includes(trimmed)) {

                cleanUsers.push(trimmed);

              }

            }

          });

          if (isLoggedIn && myCallsign && !cleanUsers.includes(myCallsign)) {

            cleanUsers.unshift(myCallsign);

          }

          onlineUsers = cleanUsers;

          if (msg.speaker && msg.speaker !== myCallsign && msg.speaker !== "RADIO_RX") {
            activeRemoteTxUser = msg.speaker;
          } else if (msg.speaker === "") {
            activeRemoteTxUser = "";
          }

          const activeSpk = (isTxActive || isPttPressed) ? myCallsign : (msg.speaker || null);

          renderOnlineUsers(activeSpk);

        }

      } else if (msg.type === "PONG") {

        if (!isLoggedIn) {

          onlineUsers = [];

          renderOnlineUsers();

          return;

        }

        if (Array.isArray(msg.users)) {

          const cleanUsers = [];

          msg.users.forEach(u => {

            if (u && typeof u === "string") {

              const trimmed = u.trim();

              if (trimmed && !cleanUsers.includes(trimmed)) {

                cleanUsers.push(trimmed);

              }

            }

          });

          if (isLoggedIn && myCallsign && !cleanUsers.includes(myCallsign)) {

            cleanUsers.unshift(myCallsign);

          }

          onlineUsers = cleanUsers;

          renderOnlineUsers();

        }

      } else if (msg.type === "SMETER") {

        if (!isTxActive && !isPttPressed) {

          setSMeter(msg.bars);

        }

      }

    }



    // ------------------------------------------------------------------------

    // DEVICE DISPLAY ADAPTATION & ANDROID APK FULL-WIDTH CALCULATOR

    // (Web page maintains exact 580px layout;

    //  Android APK calculates screen width and expands dynamically to 100% edge-to-edge)

    // ------------------------------------------------------------------------

    function isAndroidApp() {

      return !!(

        window.NativeBridge ||

        window.IS_NATIVE_ANDROID === true ||

        (window.location && window.location.href && window.location.href.startsWith("file:///android_asset/")) ||

        navigator.userAgent.includes("; wv") ||

        (navigator.userAgent.includes("Android") && navigator.userAgent.includes("Version/"))

      );

    }



    

    function checkAndApplyCompactLayout() {

      const w = window.innerWidth || (window.screen ? window.screen.width : 0);

      const h = window.innerHeight || (window.screen ? window.screen.height : 0);

      const isCompact = (w > 0 && w <= 360) || (h > 0 && h <= 480);

      if (isCompact) {

        document.documentElement.classList.add("is-poc-compact");

        document.body.classList.add("is-poc-compact");

      } else {

        document.documentElement.classList.remove("is-poc-compact");

        document.body.classList.remove("is-poc-compact");

      }

      return isCompact;

    }



    function applyAndroidAppLayout(nativeWidthDp, nativeHeightDp) {

      checkAndApplyCompactLayout();

      if (!isAndroidApp()) {

        // Web page mode: Keep exact current layout (580px max-width)

        return;

      }



      document.documentElement.classList.add("is-android-apk");

      document.body.classList.add("is-android-apk");



      // Calculate device display size

      let widthDp = nativeWidthDp;

      if (!widthDp && window.NativeBridge && typeof window.NativeBridge.getScreenWidthDp === "function") {

        try { widthDp = window.NativeBridge.getScreenWidthDp(); } catch(e) {}

      }

      if (!widthDp) {

        widthDp = window.ANDROID_SCREEN_WIDTH_DP || window.innerWidth || (window.screen ? window.screen.width : 0);

      }



      const container = document.querySelector(".container");

      if (container) {

        container.style.width = "100%";

        container.style.maxWidth = "100%";

        container.style.margin = "0 auto";

      }



      // Automatically adjust FFT spectrum canvas to match the expanded device width

      const scopeCanvasElem = document.getElementById("scopeCanvas");

      if (scopeCanvasElem && scopeCanvasElem.parentElement) {

        const parentW = scopeCanvasElem.parentElement.clientWidth;

        if (parentW > 0 && Math.abs(scopeCanvasElem.width - parentW) > 2) {

          scopeCanvasElem.width = parentW;

          if (typeof wfCanvas !== "undefined" && wfCanvas) {

            wfCanvas.width = parentW;

          }

          if (!isLoggedIn && typeof renderStaticScope === "function") {

            renderStaticScope();

          }

        }

      }



      console.log(`[LAYOUT] Android APK adaptive width calculated: ${widthDp}dp (edge-to-edge mode active)`);

    }



    // Auto-detect layout on load and resize

    if (isAndroidApp()) {

      applyAndroidAppLayout();

    }

    window.addEventListener("resize", () => {

      checkAndApplyCompactLayout();

      if (isAndroidApp()) applyAndroidAppLayout();

    });

    window.addEventListener("DOMContentLoaded", () => {

      checkAndApplyCompactLayout();

    });

    checkAndApplyCompactLayout();



    // Initialize View, Auth, Theme, PTT Mode & Responsive Layout

    setSMeter(0);

    loadMemoryChannelsFromStorage();

    updateFrequencyUI();

    updateAuthUI();

    updateActiveLinkBadgeUI();

    renderOnlineUsers();

    applyTheme(currentTheme);
      updateFrequencyUI();

    updatePttToggleModeUI();

    updatePttLockUI();

    updateSpeakerMuteUI();

    applyAudioGains();

    applyAndroidAppLayout();

    // [Startup check: preserved native session]

    window.addEventListener("DOMContentLoaded", () => {

      applyAndroidAppLayout();

      applyAudioGains();

      updatePttLockUI();

      updateSpeakerMuteUI();

      // [Startup check: preserved native session]

      if (window.NativeBridge && typeof window.NativeBridge.updatePttToggleMode === "function") {

        try { window.NativeBridge.updatePttToggleMode(isPttToggleMode); } catch(e) {}

      }



      const startupConnMode = localStorage.getItem("kclink_conn_mode") || "MANUAL";
      const userExited = localStorage.getItem("kclink_exited") === "true";
      const isNativeApk = (typeof window.NativeBridge !== "undefined" && typeof window.NativeBridge.isNativeLoggedIn === "function");
      const nativeActive = isNativeApk ? window.NativeBridge.isNativeLoggedIn() : false;
      const nativeUser = isNativeApk ? (window.NativeBridge.getNativeCallsign() || "") : "";

      if (nativeActive && nativeUser) {
        console.log("[Startup] Restoring active native session on startup:", nativeUser);
        myCallsign = nativeUser;
        isLoggedIn = true;
        sessionStorage.setItem("kclink_callsign", myCallsign);
        updateAuthUI();
      } else if (userExited || startupConnMode !== "AUTO") {
        // เมื่อเปิดโปรแกรมขึ้นมาใหม่ ต้องทำการเข้าสู่ระบบใหม่เสมอ
        isLoggedIn = false;
        updateAuthUI();
        console.log("[Startup] App started in logged-out mode. Waiting for user to login manually.");

      } else if (startupConnMode === "AUTO") {

        console.log("[AutoConnect] Mode is AUTO. Initiating direct login to active server...");

        setTimeout(() => {

          if (!isLoggedIn) {

            showToast("🚀 AUTO: กำลังเชื่อมต่อ Server อัตโนมัติ...", 2500);

            handleDirectLogin();

          }

        }, 800);

      }

    });

  
    // =========================================================================
    // 📼 ANDROID NATIVE RX VOICE LOG (Per-Device Local Storage)
    // =========================================================================
    let androidRxActivePlayBtn = null;

    function loadAndroidRxRecPrefs() {
      if (!window.NativeBridge || typeof window.NativeBridge.getRxVoicePrefs !== "function") return;
      try {
        const prefs = JSON.parse(window.NativeBridge.getRxVoicePrefs() || "{}");
        const chkRec = document.getElementById("chk-android-rx-rec");
        const chkDl = document.getElementById("chk-android-rx-auto-dl");
        if (chkRec) chkRec.checked = !!prefs.enabled;
        if (chkDl) chkDl.checked = !!prefs.autoDownload;
      } catch (e) {}
    }

    function onAndroidRxRecToggleChange() {
      if (!window.NativeBridge || typeof window.NativeBridge.setRxVoicePrefs !== "function") return;
      const chkRec = document.getElementById("chk-android-rx-rec");
      const chkDl = document.getElementById("chk-android-rx-auto-dl");
      const enabled = chkRec ? chkRec.checked : false;
      const autoDl = chkDl ? chkDl.checked : false;
      window.NativeBridge.setRxVoicePrefs(enabled, autoDl);
      showToast(enabled ? "📼 เปิดบันทึกเสียงภาครับบนเครื่องนี้แล้ว" : "⏹️ ปิดบันทึกเสียงภาครับแล้ว", 1800);
    }

    function androidRxRecPlayClip(id, btnEl) {
      if (!window.NativeBridge || typeof window.NativeBridge.playRxVoiceClip !== "function") return;
      if (androidRxActivePlayBtn && androidRxActivePlayBtn !== btnEl) {
        androidRxActivePlayBtn.textContent = "▶ เล่น";
      }
      const res = window.NativeBridge.playRxVoiceClip(String(id));
      if (res === "PLAYING") {
        btnEl.textContent = "⏹ หยุด";
        androidRxActivePlayBtn = btnEl;
      } else {
        btnEl.textContent = "▶ เล่น";
        androidRxActivePlayBtn = null;
      }
    }

    function onNativeRxPlaybackEnded() {
      if (androidRxActivePlayBtn) {
        androidRxActivePlayBtn.textContent = "▶ เล่น";
        androidRxActivePlayBtn = null;
      }
    }

    function onNativeRxClipSaved() {
      const grp = document.getElementById("android-rx-rec-group");
      if (grp && grp.classList.contains("open")) {
        androidRxRecRefreshUI();
      }
    }

    function androidRxRecDownloadClip(id) {
      if (!window.NativeBridge || typeof window.NativeBridge.downloadRxVoiceClip !== "function") return;
      window.NativeBridge.downloadRxVoiceClip(String(id));
    }

    function androidRxRecDeleteClip(id) {
      if (!window.NativeBridge || typeof window.NativeBridge.deleteRxVoiceClip !== "function") return;
      window.NativeBridge.deleteRxVoiceClip(String(id));
      androidRxRecRefreshUI();
    }

    function androidRxRecClearAll() {
      if (!window.NativeBridge || typeof window.NativeBridge.clearAllRxVoiceClips !== "function") return;
      window.NativeBridge.clearAllRxVoiceClips();
      androidRxActivePlayBtn = null;
      androidRxRecRefreshUI();
      showToast("🗑️ ล้างประวัติเสียงรับบนเครื่องนี้แล้ว", 1800);
    }

    function androidRxRecRefreshUI() {
      const listEl = document.getElementById("android-rx-rec-list");
      const summaryEl = document.getElementById("android-rx-rec-summary");
      if (!listEl || !summaryEl) return;
      if (!window.NativeBridge || typeof window.NativeBridge.getRxVoiceList !== "function") {
        summaryEl.textContent = "ไม่รองรับ NativeBridge";
        return;
      }

      try {
        const items = JSON.parse(window.NativeBridge.getRxVoiceList() || "[]");
        const totalBytes = items.reduce((acc, it) => acc + (it.sizeBytes || 0), 0);
        const totalMb = (totalBytes / (1024 * 1024)).toFixed(2);
        summaryEl.textContent = `บันทึกไว้: ${items.length} / 20 คลิป (${totalMb} MB)`;

        if (items.length === 0) {
          listEl.innerHTML = `<div style="text-align:center; padding:14px; font-size:11px; color:#64748b;">ยังไม่มีประวัติเสียงบันทึก</div>`;
          return;
        }

        listEl.innerHTML = items.map((it) => {
          const dt = new Date(it.timestamp || Date.now());
          const tStr = dt.toLocaleTimeString("th-TH", { hour12: false });
          const dStr = dt.toLocaleDateString("th-TH", { day: "2-digit", month: "2-digit" });
          const kbStr = ((it.sizeBytes || 0) / 1024).toFixed(0);
          const safeSrc = String(it.source || "Radio RX").replace(/</g, "&lt;").replace(/>/g, "&gt;");
          const safeId = String(it.id || "").replace(/'/g, "\'");
          return `
            <div style="display:flex; align-items:center; justify-content:space-between; gap:6px; background:rgba(15,23,42,0.85); border:1px solid #1e293b; border-radius:8px; padding:7px 9px;">
              <div style="min-width:0; flex:1;">
                <div style="display:flex; align-items:center; gap:6px;">
                  <span style="font-size:11px; font-weight:800; color:#34d399;">${safeSrc}</span>
                  <span style="font-size:10px; color:#94a3b8;">${dStr} ${tStr}</span>
                </div>
                <div style="font-size:10px; color:#64748b; margin-top:2px;">
                  ⏱️ ${it.durationSec || 0}s &nbsp;|&nbsp; 📦 ${kbStr} KB
                </div>
              </div>
              <div style="display:flex; align-items:center; gap:4px; flex-shrink:0;">
                <button type="button" onclick="androidRxRecPlayClip('${safeId}', this)" style="font-size:10.5px; font-weight:700; color:#e0f2fe; background:#0369a1; border:none; border-radius:5px; padding:4px 8px; cursor:pointer;">▶ เล่น</button>
                <button type="button" onclick="androidRxRecDownloadClip('${safeId}')" style="font-size:10.5px; font-weight:700; color:#d1fae5; background:#047857; border:none; border-radius:5px; padding:4px 8px; cursor:pointer;">⬇ .wav</button>
                <button type="button" onclick="androidRxRecDeleteClip('${safeId}')" style="font-size:10.5px; font-weight:700; color:#fca5a5; background:rgba(127,29,29,0.55); border:none; border-radius:5px; padding:4px 7px; cursor:pointer;">✕</button>
              </div>
            </div>
          `;
        }).join("");
      } catch (e) {
        summaryEl.textContent = "โหลดข้อมูลไม่สำเร็จ";
      }
    }

    window.addEventListener("DOMContentLoaded", () => {
      loadAndroidRxRecPrefs();
    });


    async function confirmFactoryReset() {
      const ok = confirm(
        "⚠️ ยืนยันการคืนค่าโรงงาน (Factory Reset)?\n\n" +
        "ค่า Wi-Fi บ้าน, รหัสความปลอดภัย, DDNS และค่าตั้งค่าทั้งหมดใน ESP32-S3 จะถูกล้างออก และบอร์ดจะรีสตาร์ทเข้าโหมด AP \"KCLINK RSC-1\" (192.168.4.1)\n\n" +
        "ต้องการดำเนินการต่อหรือไม่?"
      );
      if (!ok) return;

      const btn = document.getElementById("btnFactoryReset");
      if (btn) {
        btn.disabled = true;
        btn.innerText = "⏳ กำลังล้างค่าและรีบูตบอร์ด...";
      }

      try {
        const baseUrl = getStationHttpBaseUrl();
        const params = new URLSearchParams();
        if (typeof getActiveSecurityCode === "function") {
          params.append("sec_code", getActiveSecurityCode());
        }
        const res = await fetch(`${baseUrl}/api/factory-reset`, {
          method: "POST",
          body: params
        });
        const data = await res.json().catch(() => ({}));
        if (res.ok && data.status === "ok") {
          showToast("✅ คืนค่าโรงงานสำเร็จ! บอร์ดกำลังรีบูตเข้าโหมด AP (KCLINK RSC-1)", 5000);
          if (btn) btn.innerText = "✅ คืนค่าโรงงานสำเร็จ (กรุณาเชื่อม Wi-Fi: KCLINK RSC-1)";
        } else {
          showToast("❌ คืนค่าโรงงานไม่สำเร็จ: " + (data.message || res.status), 4000);
          if (btn) {
            btn.disabled = false;
            btn.innerText = "🔄 คืนค่าโรงงาน (Factory Reset)";
          }
        }
      } catch (e) {
        showToast("❌ ไม่สามารถติดต่อบอร์ด ESP32-S3 ได้", 3500);
        if (btn) {
          btn.disabled = false;
          btn.innerText = "🔄 คืนค่าโรงงาน (Factory Reset)";
        }
      }
    }

</script>

  <!-- Floating Toast Notification Banner -->

  <div id="toast-banner" class="toast-banner"></div>

</body>

</html>

)rawliteral";

#endif
