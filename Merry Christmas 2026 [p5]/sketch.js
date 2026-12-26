let white_background = true;

let n, mat;
let block_size;
let img;
function handleData(data) {
  n = data.length;
  mat = [];
  for (const row of data) {
    mat.push(row);
  }
}
async function setup() {
  await loadStrings('in.txt', handleData);
  // img = await loadImage('square_pixel_image.jpeg');
  img = await loadImage('big_square_image.jpeg');
  createCanvas(400, 400);
  textAlign(CENTER, CENTER);
  imageMode(CENTER);
  rectMode(CENTER);
  ellipseMode(CENTER);
  // saveGif('mySketch', 8);
}

var tree_t = 0;
var tree_done = false;
let tree_dt = 0.01;
var color_t = 0;
function getTreeColor(c, cond) {
  if (c == '.') {
    if (white_background) {
      return '#FFFFFF';
    } else {
      return '#000000';
    }
  }
  if (!cond) {
    if (white_background) {
      return '#000000';
    } else {
      return '#FFFFFF';
    }
  }
  if (c == '#') {
    return '#2dc80e';
  }
  if (c == 'B') {
    return '#624747';
  }
  if (c == '@') {
    return '#fb1313'
  }
  if (c == 'G') {
    if (tree_done) {
      let m = color_t % 8;
      return ['#efbf04', '#ffd324', '#fee78b', '#fff8db',
              '#fff8db', '#fee78b', '#ffd324', '#efbf04'][m];
    } else {
      return '#efbf04';
    }
  }
}
function drawTree() {
  if (image_done) {
    tree_t += tree_dt;
    if (tree_t >= 1) {
      tree_done = true;
      tree_t = 1;
    }
  }
  if (tree_done) {
    color_t += 1;
  }
  let i_to_draw = n * (1 - pow(1 - tree_t, 0.3));
  block_size = width / n;
  for (var i = 0; i < n; ++i) {
    for (var j = 0; j < n; ++j) {
      stroke(255);
      fill(getTreeColor(mat[i][j], image_done && i <= i_to_draw));
      rect((j + 0.5)*block_size, (i + 0.5)*block_size, block_size, block_size);
    }
  }
}

var image_t = 0;
var image_done = false;
let image_dt = 0.005;
function drawImage() {
  image_t += image_dt;
  if (image_t >= 1) {
    image_t = 1;
    image_done = true;
  }
  let x = width / 2 + (width/2)*sin(4*PI*image_t)*pow(1-image_t, 0.3);
  let y = height - (height - block_size) * image_t + (height/20)*sin(4*PI*image_t)*pow(1-image_t, 0.3);
  let image_size = block_size*2 + (block_size)*sin(3*PI*image_t + PI)*pow(1-image_t, 0.3);
  image(img, x, y, image_size, image_size);
}

function draw() {
  background(0);
  drawTree();
  drawImage();
}