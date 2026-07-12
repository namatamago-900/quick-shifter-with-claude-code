---
name: commit-push-pr
description: 変更済みファイルをコミット・プッシュし、GitHub Pull Request を作成する。ベストプラクティスに従い、安全で意味のある PR を生成する。引数としてコミット対象ファイル・変更サマリー・テスト結果を受け取ることができる。
---

# commit-push-pr スキル

変更済みファイルをコミット・プッシュし、Pull Request を作成する。

## 手順

### 1. 事前確認

以下を並列で確認する：

```sh
git status                    # 未コミットファイルの確認
git diff                      # 未ステージの変更内容
git log --oneline -5          # 直近のコミットメッセージスタイルを把握
git branch --show-current     # 現在のブランチを確認
```

- **main / master ブランチに直接コミットしない。** 該当する場合は新規ブランチを作成する。
- `.env` / `credentials` / `*.key` 等の機密ファイルがステージに混入しないか確認する。

### 2. ファイルのステージング

`git add -A` / `git add .` は使用禁止。変更ファイルを個別に指定する：

```sh
git add path/to/file1 path/to/file2 ...
```

ステージ後に `git diff --staged` で内容を最終確認する。

### 3. コミットメッセージの作成

Conventional Commits 形式を使用する：

```
<type>(<scope>): <要約（日本語可、50字以内）>

<本文（任意）: 変更の背景・理由。何を・なぜ変えたか>
```

**type の選択基準：**

| type | 用途 |
|------|------|
| `feat` | 新機能の追加 |
| `fix` | バグ修正 |
| `refactor` | 動作変更なしの構造改善 |
| `docs` | ドキュメントのみの変更 |
| `test` | テストの追加・修正 |
| `chore` | ビルド設定・依存関係等の雑務 |
| `perf` | パフォーマンス改善 |

コミットは HEREDOC で行う：

```sh
git commit -m "$(cat <<'EOF'
feat(sensors): RPMパルス割り込みのデバウンス処理を追加

割り込みノイズによる誤カウントを防ぐため、最小パルス間隔の
フィルタリングを sensors.cpp に実装した。

Co-Authored-By: Claude Sonnet 4.6 <noreply@anthropic.com>
EOF
)"
```

**禁止事項：**
- `--no-verify` の使用
- pre-commit hook の回避
- 空のコミットメッセージ

pre-commit hook が失敗した場合は `--amend` せず、問題を修正してから新規コミットを作成する。

### 4. リモートへのプッシュ

```sh
git push -u origin <branch-name>
```

**禁止事項：**
- `--force` / `--force-with-lease` による main/master へのプッシュ
- `--no-verify` の使用

### 5. Pull Request の作成

```sh
gh pr create --title "<PRタイトル（70字以内）>" --body "$(cat <<'EOF'
## Summary
- [変更点1]
- [変更点2]

## Test plan
- [ ] コンパイル成功（エラーなし）
- [ ] [テスト観点1]
- [ ] [テスト観点2]

## リソース使用量（組み込みの場合）
- Flash: X bytes (Y%)
- RAM: X bytes (Y%)

🤖 Generated with [Claude Code](https://claude.com/claude-code)
EOF
)"
```

**PR タイトルのルール：**
- 70字以内・体言止め or 動詞で終わる
- 何をしたか（What）を端的に伝える
- `feat:` 等の prefix は不要（タイトルは平文）

### 6. 完了報告

PR の URL をユーザーに提示する。

例：`/commit-push-pr src/sensors.cpp src/gear_logic.cpp "RPMデバウンス処理の追加" "コンパイル通過・RAM使用率62%"`
