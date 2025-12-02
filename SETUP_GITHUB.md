# Setting Up GitHub Repository

Follow these steps to push this repository to GitHub and enable GitHub Pages.

## Step 1: Create GitHub Repository

1. Go to [GitHub](https://github.com/new)
2. Create a new repository:
   - **Name**: `xiao-esp32s3-getting-started` (or your preferred name)
   - **Description**: "Getting started guide for Seeed XIAO ESP32S3 with PlatformIO"
   - **Visibility**: Public (recommended for open source)
   - **DO NOT** initialize with README, .gitignore, or license (we already have these)

## Step 2: Add Remote and Push

Run these commands in your project directory:

```bash
# Add remote (replace YOUR_USERNAME with your GitHub username)
git remote add origin https://github.com/YOUR_USERNAME/xiao-esp32s3-getting-started.git

# Stage all files
git add .

# Commit
git commit -m "Initial commit: XIAO ESP32S3 Getting Started guide"

# Push to GitHub
git branch -M main
git push -u origin main
```

## Step 3: Enable GitHub Pages

1. Go to your repository on GitHub
2. Click **Settings** → **Pages**
3. Under **Source**, select:
   - **Branch**: `main`
   - **Folder**: `/ (root)`
4. Click **Save**
5. Your site will be available at: `https://YOUR_USERNAME.github.io/xiao-esp32s3-getting-started/`

## Step 4: Update Links (Optional)

After pushing, you may want to update:
- Links in `README.md` to point to your actual repository
- Links in `index.html` to point to your repository
- Any other references to the repository URL

## Step 5: Verify

1. Check that all files are on GitHub
2. Verify GitHub Pages is working (may take a few minutes)
3. Test the examples locally
4. Share your repository! 🎉

## Troubleshooting

### GitHub Pages Not Working
- Check that `index.html` is in the root directory
- Verify the Pages source is set to `main` branch
- Wait a few minutes for GitHub to build the site
- Check the Actions tab for any build errors

### Push Errors
- Verify your GitHub credentials are set up
- Check that the remote URL is correct: `git remote -v`
- Ensure you have write access to the repository

### Missing Files
- Check `.gitignore` isn't excluding important files
- Verify all files were added: `git status`

## Next Steps

- Add a description to your GitHub repository
- Add topics/tags: `esp32`, `esp32s3`, `platformio`, `seeed`, `xiao`, `arduino`
- Consider adding a repository banner image
- Share with the community!

